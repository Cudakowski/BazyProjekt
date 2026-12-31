# Dokumentacja Projektu na przedmiot Bazy Danych
**Temat projektu:** System zarządzania wypożyczalnią sprzętu filmowego i fotograficznego  
**Technologie:** PostgreSQL (SZBD), C++ / wxWidgets / libpqxx

---

# Założenia Funkcjonalne

## I. Projekt koncepcji, założenia

### 1. Zdefiniowanie tematu projektu

#### Krótki opis zadania
Przedmiotem projektu jest zaprojektowanie oraz implementacja relacyjnej bazy danych w systemie zarządzania bazą danych **PostgreSQL** wraz z dedykowaną aplikacją kliencką z graficznym interfejsem użytkownika (GUI) napisaną w języku **C++** z wykorzystaniem biblioteki **wxWidgets**. System ma wspierać codzienną działalność wyspecjalizowanej wypożyczalni sprzętu fotograficznego i filmowego (aparatów, kamer, obiektywów, oświetlenia, stabilizatorów oraz akcesoriów studyjnych).

#### Cele projektu
* **Automatyzacja i cyfryzacja procesów biznesowych:** Zastąpienie rozproszonej ewidencji papierowej lub arkuszy kalkulacyjnych spójnym, scentralizowanym systemem bazodanowym.
* **Zapewnienie spójności i bezpieczeństwa danych:** Wyeliminowanie błędów ludzkich (takich jak podwójna rezerwacja tego samego egzemplarza na nakładające się terminy lub wydanie sprzętu przekazanego do serwisu) poprzez wykorzystanie więzów integralności, ograniczeń domenowych oraz wyzwalaczy (triggerów) po stronie serwera bazy danych.
* **Kontrola stanu technicznego i rentowności floty sprzętowej:** Bieżące monitorowanie historii napraw, przeglądów okresowych oraz generowanie zestawień analitycznych dotyczących dochodowości poszczególnych egzemplarzy i zestawów promocyjnych.
* **Bezpieczeństwo i separacja uprawnień:** Wdrożenie wielopoziomowego systemu autoryzacji opartego na natywnych rolach bazy danych PostgreSQL, dostosowanego do obowiązków służbowych pracowników.

#### Główne zadania realizowane przez system
1. Prowadzenie szczegółowej ewidencji asortymentu (z rozróżnieniem na konkretne egzemplarze po numerach seryjnych, ich kategorie, producentów, stawki dobowe, kaucje oraz aktualny stan techniczny).
2. Zarządzanie bazą klientów indywidualnych i firmowych wraz z weryfikacją ich danych identyfikacyjnych (PESEL, numer dowodu osobistego).
3. Obsługa pełnego cyklu życia wypożyczenia: od rezerwacji i wydania wielu sztuk sprzętu (lub całych zestawów promocyjnych) w ramach jednej umowy, przez zwrot sprzętu, aż po automatyczne naliczanie opłat karnych za nieterminowy zwrot.
4. Rejestracja zgłoszeń serwisowych i przeglądów okresowych wraz z automatyczną aktualizacją dostępności sprzętu w ofercie wypożyczalni.
5. Generowanie raportów analitycznych i zestawień zarządczych wspierających podejmowanie decyzji biznesowych.

---

### 2. Analiza wymagań użytkownika

System projektowany jest z myślą o trzech grupach użytkowników wewnętrznych, z których każda posiada odrębny zakres obowiązków oraz przypisany poziom dostępu do bazy danych:

#### A. Kasjer (Pracownik obsługi klienta)
* **Wymagania funkcjonalne:**
  * Rejestrowanie nowych klientów w bazie oraz aktualizacja ich danych kontaktowych.
  * Przeglądanie katalogu dostępnego sprzętu oraz gotowych zestawów promocyjnych wraz z informacją o stawkach dobowych i wymaganej kaucji.
  * Tworzenie nowych umów wypożyczenia oraz rezerwacji obejmujących pojedyncze egzemplarze sprzętu lub pakiety promocyjne.
  * Rejestrowanie zwrotu sprzętu wraz z odnotowaniem ewentualnych uwag dotyczących jego stanu po zwrocie.
  * Podgląd naliczonych opłat podstawowych, kaucji oraz automatycznie wyliczonych kar za przetrzymanie sprzętu.
* **Ograniczenia:** Brak możliwości trwałego usuwania rekordów historycznych, modyfikacji cenników sprzętu oraz ingerencji w dokumentację serwisową.

#### B. Serwisant (Technik utrzymania sprzętu)
* **Wymagania funkcjonalne:**
  * Przeglądanie pełnej listy sprzętu wraz z historią dotychczasowych napraw oraz terminami obowiązkowych przeglądów okresowych.
  * Otwieranie nowych zgłoszeń serwisowych (przegląd okresowy, naprawa gwarancyjna, naprawa uszkodzenia z winy klienta) i określanie ich kosztów.
  * Zamykanie zakończonych napraw oraz aktualizacja daty ostatniego przeglądu technicznego.
  * Zmiana statusu technicznego konkretnego egzemplarza (np. wycofanie sprzętu z eksploatacji).
* **Ograniczenia:** Brak dostępu do danych osobowych klientów (PESEL, adresy) oraz danych finansowych dotyczących umów wypożyczeń.

#### C. Administrator (Kierownik wypożyczalni)
* **Wymagania funkcjonalne:**
  * Pełny dostęp do wszystkich modułów systemu (CRUD – tworzenie, odczyt, aktualizacja i usuwanie danych we wszystkich tabelach).
  * Zarządzanie ofertą wypożyczalni: dodawanie nowego sprzętu, definiowanie kategorii, producentów oraz tworzenie i modyfikacja zestawów promocyjnych.
  * Zarządzanie ewidencją pracowników i przypisywanie im odpowiednich ról w systemie.
  * Dostęp do wszystkich raportów analitycznych i zestawień finansowych (dochodowość sprzętu, klienci podwyższonego ryzyka, zaległe przeglądy).

#### D. Wymagania pozafunkcjonalne i systemowe
* Cały interfejs użytkownika oraz wszystkie obiekty bazodanowe (tabele, atrybuty, widoki, funkcje, komunikaty błędów) muszą być zrealizowane w **języku polskim**.
* System musi uniemożliwiać zapisanie w bazie danych niespójnych lub błędnych wartości (np. ujemnych cen, niepoprawnego formatu numeru PESEL, daty zwrotu wcześniejszej niż data wypożyczenia).

---

### 3. Zaprojektowanie funkcji

Na podstawie analizy wymagań użytkowników zdefiniowano zestaw podstawowych funkcji (operacji na danych), które będzie realizować projektowana baza danych:
<!-- TODO: nazwy do zmiany -->
#### Moduł ewidencji zasobów i kontrahentów
* **F01 – Zarządzanie kartoteką sprzętu:** Dodawanie, edycja i przeglądanie egzemplarzy sprzętu z przypisaniem do kategorii, producenta i stanu technicznego.
* **F02 – Zarządzanie słownikami systemowymi:** Dodawanie i aktualizacja słowników kategorii sprzętu, producentów oraz dopuszczalnych stanów technicznych.
* **F03 – Zarządzanie bazą klientów:** Rejestracja nowych klientów wraz z walidacją unikalności i poprawności numeru PESEL, numeru dowodu osobistego oraz adresu e-mail, a także wyszukiwanie i edycja danych klientów.
* **F04 – Zarządzanie pracownikami i rolami:** Ewidencja pracowników wypożyczalni oraz uwierzytelnianie użytkowników w oparciu o role bazodanowe (`rola_kasjer`, `rola_serwisant`, `rola_administrator`).
* **F05 – Zarządzanie zestawami promocyjnymi:** Tworzenie pakietów łączących wiele egzemplarzy sprzętu w jednej obniżonej cenie dobowej oraz przypisywanie konkretnego sprzętu do zestawów.

#### Moduł obsługi wypożyczeń i walidacji
* **F06 – Rejestracja nowej umowy wypożyczenia:** Utworzenie nagłówka wypożyczenia dla wybranego klienta i pracownika z określeniem planowanego okresu najmu oraz pobranej kaucji.
* **F07 – Przypisywanie sprzętu i zestawów do wypożyczenia:** Dodawanie pozycji do umowy z zachowaniem historycznej stawki dobowej z dnia zawarcia umowy.
* **F08 – Automatyczna weryfikacja dostępności sprzętu (wyzwalacz):** Blokada dodania sprzętu do umowy w przypadku, gdy dany egzemplarz posiada status wykluczający najem (np. *„W serwisie”*) lub posiada kolizję terminów z inną aktywną rezerwacją bądź wypożyczeniem.
* **F09 – Rejestracja zwrotu i automatyczne naliczanie kar (wyzwalacz):** Uzupełnienie daty rzeczywistego zwrotu sprzętu, automatyczna zmiana statusu umowy na *„Zakończone”* oraz wyliczenie kary za przetrzymanie (w wysokości 150% stawki dobowej za każdy dzień opóźnienia).

#### Moduł serwisowy
* **F10 – Rejestracja i obsługa zgłoszeń serwisowych:** Przyjmowanie sprzętu do naprawy lub przeglądu okresowego wraz z ewidencją kosztów i określeniem, czy usterka powstała z winy klienta.
* **F11 – Automatyczna synchronizacja stanu technicznego (wyzwalacz):** Automatyczna zmiana statusu sprzętu na *„W serwisie”* w chwili otwarcia zgłoszenia serwisowego oraz przywrócenie statusu *„Sprawny”* i aktualizacja daty ostatniego przeglądu po zamknięciu naprawy.

#### Moduł raportowania i analityki (widoki z agregacją)
* **F12 – Raport najbardziej dochodowego sprzętu:** Zestawienie egzemplarzy generujących najwyższy łączny przychód z najmu (wykorzystujące funkcje agregujące `SUM`, `COUNT` oraz klauzule `GROUP BY` i `HAVING`).
* **F13 – Raport klientów podwyższonego ryzyka:** Wykaz klientów, którym wielokrotnie naliczono kary za nieterminowy zwrot sprzętu (`GROUP BY` z warunkiem `HAVING COUNT(*) >= 2`).
* **F14 – Raport sprzętu wymagającego przeglądu okresowego:** Lista egzemplarzy, dla których upłynął zdefiniowany interwał dni od daty ostatniego przeglądu technicznego, wraz z wyliczeniem liczby dni po terminie.
* **F15 – Raport aktywnych wypożyczeń i historii serwisowej:** Bieżący podgląd sprzętu wydanego klientom oraz zestawienie kosztów napraw w podziale na kategorie sprzętu.

## II. Diagram ERD


```mermaid
erDiagram

    %% tabele słownikowe

    kategorie_sprzetu {
        INT id_kategorii PK
        VARCHAR nazwa_kategorii UK
        TEXT opis
    }

    producenci {
        INT id_producenta PK
        VARCHAR nazwa_producenta UK
        VARCHAR kraj_pochodzenia
    }

    stany_techniczne {
        INT id_stanu PK
        VARCHAR nazwa_stanu UK
        BOOLEAN czy_dostepny_do_wypozyczenia
    }


    %% encje

    pracownicy {
        INT id_pracownika PK
        VARCHAR imie
        VARCHAR nazwisko
        VARCHAR stanowisko
        VARCHAR login_systemowy UK
        VARCHAR telefon
        DATE data_zatrudnienia
        BOOLEAN aktywny
    }

    klienci {
        INT id_klienta PK
        VARCHAR imie
        VARCHAR nazwisko
        CHAR pesel UK
        VARCHAR nr_dowodu UK
        VARCHAR telefon
        VARCHAR email UK
        VARCHAR adres_zamieszkania
        DATE data_rejestracji
    }

    sprzet {
        INT id_sprzetu PK
        INT id_kategorii FK
        INT id_producenta FK
        INT id_stanu FK
        VARCHAR model
        VARCHAR numer_seryjny UK
        NUMERIC cena_dobowa
        NUMERIC kaucja_zwrotna
        DATE data_zakupu
        DATE data_ostatniego_przegladu
        INT interwal_przegladu_dni
    }

    wypozyczenia {
        INT id_wypozyczenia PK
        INT id_klienta FK
        INT id_pracownika FK
        DATE data_od
        DATE data_do
        DATE data_rzeczywistego_zwrotu
        NUMERIC pobrana_kaucja
        NUMERIC naliczona_kara
        VARCHAR status_wypozyczenia
    }

    pozycje_wypozyczenia {
        INT id_wypozyczenia PK, FK
        INT id_sprzetu PK, FK
        NUMERIC stawka_dobowa_w_dniu_najmu
        VARCHAR uwagi_przy_zwrocie
    }

    serwisy {
        INT id_serwisu PK
        INT id_sprzetu FK
        INT id_pracownika FK
        DATE data_przyjecia
        DATE data_zakonczenia
        VARCHAR typ_serwisu
        TEXT opis_usterki
        NUMERIC koszt_serwisu
        BOOLEAN czy_wina_klienta
    }


    zestawy_promocyjne {
        INT id_zestawu PK
        VARCHAR nazwa_zestawu UK
        TEXT opis_zestawu
        NUMERIC cena_dobowa_pakietu
        BOOLEAN aktywny
    }

    elementy_zestawu {
        INT id_zestawu PK, FK
        INT id_sprzetu PK, FK
    }

    wypozyczenia_zestawow {
        INT id_wypozyczenia PK, FK
        INT id_zestawu PK, FK
        NUMERIC stawka_pakietu_w_dniu_najmu
    }



    %% relacje

    sprzet ||--o{ serwisy : ""
    pracownicy ||--o{ serwisy : ""

    kategorie_sprzetu ||--o{ sprzet : ""
    producenci ||--o{ sprzet : ""
    stany_techniczne ||--o{ sprzet : ""

    klienci ||--o{ wypozyczenia : ""
    pracownicy ||--o{ wypozyczenia : ""


    wypozyczenia ||--o{ pozycje_wypozyczenia : ""
    sprzet ||--o{ pozycje_wypozyczenia : ""


    zestawy_promocyjne ||--o{ elementy_zestawu : ""

    wypozyczenia ||--o{ wypozyczenia_zestawow : ""
    sprzet ||--o{ elementy_zestawu : ""
    zestawy_promocyjne ||--o{ wypozyczenia_zestawow : ""

```


## III. Projekt logiczny

### 7. Projektowanie tabel, kluczy, indeksów

W oparciu o zdefiniowany diagram ERD zaprojektowano relacyjny schemat bazy danych dla systemu zarządzania wypożyczalnią sprzętu filmowego i fotograficznego w SZBD **PostgreSQL**. Struktura składa się z 12 tabel, podzielonych na trzy logiczne grupy:
* **Tabele słownikowe (3):** `kategorie_sprzetu`, `producenci`, `stany_techniczne`.
* **Encje główne i transakcyjne (6):** `pracownicy`, `klienci`, `sprzet`, `wypozyczenia`, `serwisy`, `zestawy_promocyjne`.
* **Tabele asocjacyjne rozbijające relacje N:M (3):** `pozycje_wypozyczenia`, `elementy_zestawu`, `wypozyczenia_zestawow`.

#### Klucze i więzy integralności
* **Klucze główne (PK):** Dla tabel słownikowych i encji głównych zastosowano klucze typu `SERIAL` (autoinkrementowana liczba całkowita `INT4`). Dla tabel asocjacyjnych (`pozycje_wypozyczenia`, `elementy_zestawu`, `wypozyczenia_zestawow`) zastosowano **klucze główne złożone** z kluczy obcych łączonych encji.
* **Klucze obce (FK):** Zdefiniowano politykę spójności referencyjnej:
  * `ON UPDATE CASCADE` – dla relacji ze słownikami (ewentualna zmiana identyfikatora w słowniku propaguje się automatycznie).
  * `ON DELETE RESTRICT` – dla relacji chroniących historię biznesową (blokada usunięcia klienta posiadającego wypożyczenia lub sprzętu występującego na umowach/w zestawach).
  * `ON DELETE CASCADE` – dla relacji rodzic–szczegóły (np. usunięcie nagłówka wypożyczenia usuwa powiązane z nim pozycje; usunięcie sprzętu usuwa jego historię serwisową).

#### Strategia indeksowania
PostgreSQL automatycznie tworzy indeksy typu **B-tree** dla wszystkich kluczy głównych (`PRIMARY KEY`) oraz ograniczeń unikalności (`UNIQUE`). Dodatkowo, w celu przyspieszenia najczęstszych zapytań wyszukiwawczych, złączeń oraz sprawdzania kolizji terminów w wyzwalaczach, zaprojektowano następujące indeksy:
1. `idx_klienci_nazwisko` – indeks na kolumnie `klienci(nazwisko)` przyspieszający wyszukiwanie klientów po nazwisku przez kasjera.
2. `idx_sprzet_model` – indeks na `sprzet(model)` usprawniający filtrowanie katalogu sprzętu.
3. `idx_wypozyczenia_daty_status` – indeks złożony na `wypozyczenia(status_wypozyczenia, data_od, data_do)` kluczowy dla wydajności wyzwalacza weryfikującego nakładanie się terminów rezerwacji.
4. `idx_serwisy_sprzet_data` – indeks na `serwisy(id_sprzetu, data_zakonczenia)` przyspieszający wyszukiwanie otwartych zgłoszeń serwisowych dla danego egzemplarza.

#### Projekt struktury bazy danych w języku SQL

```sql
-- Tabele słownikowe


CREATE TABLE kategorie_sprzetu (
    id_kategorii SERIAL PRIMARY KEY,
    nazwa_kategorii VARCHAR(50) NOT NULL UNIQUE,
    opis TEXT
);

CREATE TABLE producenci (
    id_producenta SERIAL PRIMARY KEY,
    nazwa_producenta VARCHAR(60) NOT NULL UNIQUE,
    kraj_pochodzenia VARCHAR(40)
);

CREATE TABLE stany_techniczne (
    id_stanu SERIAL PRIMARY KEY,
    nazwa_stanu VARCHAR(30) NOT NULL UNIQUE, -- np. 'Sprawny', 'W serwisie', 'Wymaga przeglądu', 'Wycofany'
    czy_dostepny_do_wypozyczenia BOOLEAN NOT NULL DEFAULT TRUE
);


-- Główne encje


CREATE TABLE pracownicy (
    id_pracownika SERIAL PRIMARY KEY,
    imie VARCHAR(40) NOT NULL,
    nazwisko VARCHAR(60) NOT NULL,
    stanowisko VARCHAR(40) NOT NULL CHECK (stanowisko IN ('Kasjer', 'Serwisant', 'Administrator')),
    login_systemowy VARCHAR(40) NOT NULL UNIQUE,
    telefon VARCHAR(15) NOT NULL,
    data_zatrudnienia DATE NOT NULL DEFAULT CURRENT_DATE,
    aktywny BOOLEAN NOT NULL DEFAULT TRUE
);

CREATE TABLE klienci (
    id_klienta SERIAL PRIMARY KEY,
    imie VARCHAR(40) NOT NULL,
    nazwisko VARCHAR(60) NOT NULL,
    pesel CHAR(11) NOT NULL UNIQUE CHECK (pesel ~ '^[0-9]{11}$'),
    nr_dowodu VARCHAR(15) NOT NULL UNIQUE,
    telefon VARCHAR(15) NOT NULL,
    email VARCHAR(100) NOT NULL UNIQUE CHECK (email LIKE '%@%.%'),
    adres_zamieszkania VARCHAR(150) NOT NULL,
    data_rejestracji DATE NOT NULL DEFAULT CURRENT_DATE
);

CREATE TABLE sprzet (
    id_sprzetu SERIAL PRIMARY KEY,
    id_kategorii INT NOT NULL REFERENCES kategorie_sprzetu(id_kategorii) ON UPDATE CASCADE,
    id_producenta INT NOT NULL REFERENCES producenci(id_producenta) ON UPDATE CASCADE,
    id_stanu INT NOT NULL REFERENCES stany_techniczne(id_stanu) ON UPDATE CASCADE,
    model VARCHAR(80) NOT NULL,
    numer_seryjny VARCHAR(50) NOT NULL UNIQUE,
    cena_dobowa NUMERIC(8,2) NOT NULL CHECK (cena_dobowa > 0),
    kaucja_zwrotna NUMERIC(8,2) NOT NULL CHECK (kaucja_zwrotna >= 0),
    data_zakupu DATE NOT NULL,
    data_ostatniego_przegladu DATE NOT NULL,
    interwal_przegladu_dni INT NOT NULL DEFAULT 180 CHECK (interwal_przegladu_dni > 0)
);

CREATE TABLE wypozyczenia (
    id_wypozyczenia SERIAL PRIMARY KEY,
    id_klienta INT NOT NULL REFERENCES klienci(id_klienta) ON DELETE RESTRICT,
    id_pracownika INT NOT NULL REFERENCES pracownicy(id_pracownika),
    data_od DATE NOT NULL,
    data_do DATE NOT NULL,
    data_rzeczywistego_zwrotu DATE,
    pobrana_kaucja NUMERIC(9,2) NOT NULL DEFAULT 0 CHECK (pobrana_kaucja >= 0),
    naliczona_kara NUMERIC(9,2) NOT NULL DEFAULT 0 CHECK (naliczona_kara >= 0),
    status_wypozyczenia VARCHAR(25) NOT NULL DEFAULT 'Aktywne'
        CHECK (status_wypozyczenia IN ('Rezerwacja', 'Aktywne', 'Zakończone', 'Anulowane')),
    CONSTRAINT chk_daty_wypozyczenia CHECK (data_do >= data_od),
    CONSTRAINT chk_data_zwrotu CHECK (data_rzeczywistego_zwrotu IS NULL OR data_rzeczywistego_zwrotu >= data_od)
);

CREATE TABLE pozycje_wypozyczenia (
    id_wypozyczenia INT NOT NULL REFERENCES wypozyczenia(id_wypozyczenia) ON DELETE CASCADE,
    id_sprzetu INT NOT NULL REFERENCES sprzet(id_sprzetu) ON DELETE RESTRICT,
    stawka_dobowa_w_dniu_najmu NUMERIC(8,2) NOT NULL CHECK (stawka_dobowa_w_dniu_najmu > 0),
    uwagi_przy_zwrocie VARCHAR(255),
    PRIMARY KEY (id_wypozyczenia, id_sprzetu)
);

CREATE TABLE serwisy (
    id_serwisu SERIAL PRIMARY KEY,
    id_sprzetu INT NOT NULL REFERENCES sprzet(id_sprzetu) ON DELETE CASCADE,
    id_pracownika INT NOT NULL REFERENCES pracownicy(id_pracownika),
    data_przyjecia DATE NOT NULL DEFAULT CURRENT_DATE,
    data_zakonczenia DATE,
    typ_serwisu VARCHAR(30) NOT NULL CHECK (typ_serwisu IN ('Przegląd okresowy', 'Naprawa gwarancyjna', 'Naprawa uszkodzenia')),
    opis_usterki TEXT NOT NULL,
    koszt_serwisu NUMERIC(8,2) NOT NULL DEFAULT 0 CHECK (koszt_serwisu >= 0),
    czy_wina_klienta BOOLEAN NOT NULL DEFAULT FALSE,
    CONSTRAINT chk_daty_serwisu CHECK (data_zakonczenia IS NULL OR data_zakonczenia >= data_przyjecia)
);



CREATE TABLE zestawy_promocyjne (
    id_zestawu SERIAL PRIMARY KEY,
    nazwa_zestawu VARCHAR(100) NOT NULL UNIQUE,
    opis_zestawu TEXT,
    cena_dobowa_pakietu NUMERIC(9,2) NOT NULL CHECK (cena_dobowa_pakietu > 0),
    aktywny BOOLEAN NOT NULL DEFAULT TRUE
);

CREATE TABLE elementy_zestawu (
    id_zestawu INT NOT NULL REFERENCES zestawy_promocyjne(id_zestawu) ON DELETE CASCADE,
    id_sprzetu INT NOT NULL REFERENCES sprzet(id_sprzetu) ON DELETE RESTRICT,
    PRIMARY KEY (id_zestawu, id_sprzetu)
);

CREATE TABLE wypozyczenia_zestawow (
    id_wypozyczenia INT NOT NULL REFERENCES wypozyczenia(id_wypozyczenia) ON DELETE CASCADE,
    id_zestawu INT NOT NULL REFERENCES zestawy_promocyjne(id_zestawu) ON DELETE RESTRICT,
    stawka_pakietu_w_dniu_najmu NUMERIC(9,2) NOT NULL CHECK (stawka_pakietu_w_dniu_najmu > 0),
    PRIMARY KEY (id_wypozyczenia, id_zestawu)
);


-- Indexy wydajnościowe


CREATE INDEX idx_klienci_nazwisko ON klienci(nazwisko);
CREATE INDEX idx_sprzet_model ON sprzet(model);
CREATE INDEX idx_wypozyczenia_daty_status ON wypozyczenia(status_wypozyczenia, data_od, data_do);
CREATE INDEX idx_serwisy_sprzet_data ON serwisy(id_sprzetu, data_zakonczenia);
```

---

### 8. Słowniki danych

Poniżej zestawiono szczegółowy słownik danych dla wszystkich tabel, określający typy (dziedziny), ograniczenia oraz znaczenie biznesowe każdego atrybutu.

#### Tabela: `kategorie_sprzetu`
| Atrybut | Typ danych (Dziedzina) | Ograniczenia | Opis |
| :--- | :--- | :--- | :--- |
| `id_kategorii` | `SERIAL` (`INT`) | `PK`, `NOT NULL` | Unikalny identyfikator kategorii |
| `nazwa_kategorii` | `VARCHAR(50)` | `NOT NULL`, `UNIQUE` | Nazwa kategorii (np. Aparaty, Obiektywy, Oświetlenie) |
| `opis` | `TEXT` | `NULL` | Opcjonalny opis zakresu kategorii |

#### Tabela: `producenci`
| Atrybut | Typ danych (Dziedzina) | Ograniczenia | Opis |
| :--- | :--- | :--- | :--- |
| `id_producenta` | `SERIAL` (`INT`) | `PK`, `NOT NULL` | Unikalny identyfikator producenta |
| `nazwa_producenta` | `VARCHAR(60)` | `NOT NULL`, `UNIQUE` | Nazwa marki (np. Sony, Canon, DJI) |
| `kraj_pochodzenia` | `VARCHAR(40)` | `NULL` | Kraj siedziby producenta |

#### Tabela: `stany_techniczne`
| Atrybut | Typ danych (Dziedzina) | Ograniczenia | Opis |
| :--- | :--- | :--- | :--- |
| `id_stanu` | `SERIAL` (`INT`) | `PK`, `NOT NULL` | Unikalny identyfikator stanu technicznego |
| `nazwa_stanu` | `VARCHAR(30)` | `NOT NULL`, `UNIQUE` | Nazwa statusu (np. Sprawny, W serwisie, Wycofany) |
| `czy_dostepny_do_wypozyczenia` | `BOOLEAN` | `NOT NULL`, `DEFAULT TRUE` | Flaga logiczna określająca możliwość najmu |

#### Tabela: `pracownicy`
| Atrybut | Typ danych (Dziedzina) | Ograniczenia | Opis |
| :--- | :--- | :--- | :--- |
| `id_pracownika` | `SERIAL` (`INT`) | `PK`, `NOT NULL` | Unikalny identyfikator pracownika |
| `imie` | `VARCHAR(40)` | `NOT NULL` | Imię pracownika |
| `nazwisko` | `VARCHAR(60)` | `NOT NULL` | Nazwisko pracownika |
| `stanowisko` | `VARCHAR(40)` | `NOT NULL`, `CHECK IN ('Kasjer', 'Serwisant', 'Administrator')` | Rola służbowa pracownika |
| `login_systemowy` | `VARCHAR(40)` | `NOT NULL`, `UNIQUE` | Login powiązany z rolą w systemie |
| `telefon` | `VARCHAR(15)` | `NOT NULL` | Numer telefonu służbowego |
| `data_zatrudnienia` | `DATE` | `NOT NULL`, `DEFAULT CURRENT_DATE` | Data rozpoczęcia pracy |
| `aktywny` | `BOOLEAN` | `NOT NULL`, `DEFAULT TRUE` | Czy pracownik jest obecnie zatrudniony |

#### Tabela: `klienci`
| Atrybut | Typ danych (Dziedzina) | Ograniczenia | Opis |
| :--- | :--- | :--- | :--- |
| `id_klienta` | `SERIAL` (`INT`) | `PK`, `NOT NULL` | Unikalny identyfikator klienta |
| `imie` | `VARCHAR(40)` | `NOT NULL` | Imię klienta |
| `nazwisko` | `VARCHAR(60)` | `NOT NULL` | Nazwisko klienta |
| `pesel` | `CHAR(11)` | `NOT NULL`, `UNIQUE`, `CHECK (pesel ~ '^[0-9]{11}$')` | Numer PESEL (dokładnie 11 cyfr) |
| `nr_dowodu` | `VARCHAR(15)` | `NOT NULL`, `UNIQUE` | Seria i numer dowodu osobistego |
| `telefon` | `VARCHAR(15)` | `NOT NULL` | Numer kontaktowy klienta |
| `email` | `VARCHAR(100)` | `NOT NULL`, `UNIQUE`, `CHECK (email LIKE '%@%.%')` | Adres poczty elektronicznej |
| `adres_zamieszkania` | `VARCHAR(150)` | `NOT NULL` | Pełny adres korespondencyjny klienta |
| `data_rejestracji` | `DATE` | `NOT NULL`, `DEFAULT CURRENT_DATE` | Data założenia kartoteki klienta |

#### Tabela: `sprzet`
| Atrybut | Typ danych (Dziedzina) | Ograniczenia | Opis |
| :--- | :--- | :--- | :--- |
| `id_sprzetu` | `SERIAL` (`INT`) | `PK`, `NOT NULL` | Unikalny identyfikator egzemplarza |
| `id_kategorii` | `INT` | `FK`, `NOT NULL` | Odwołanie do `kategorie_sprzetu` |
| `id_producenta` | `INT` | `FK`, `NOT NULL` | Odwołanie do `producenci` |
| `id_stanu` | `INT` | `FK`, `NOT NULL` | Odwołanie do `stany_techniczne` |
| `model` | `VARCHAR(80)` | `NOT NULL` | Nazwa modelu urządzenia |
| `numer_seryjny` | `VARCHAR(50)` | `NOT NULL`, `UNIQUE` | Unikalny numer fabryczny egzemplarza |
| `cena_dobowa` | `NUMERIC(8,2)` | `NOT NULL`, `CHECK (> 0)` | Podstawowa stawka najmu za dobę (PLN) |
| `kaucja_zwrotna` | `NUMERIC(8,2)` | `NOT NULL`, `CHECK (>= 0)` | Kwota wymaganej kaucji zwrotnej (PLN) |
| `data_zakupu` | `DATE` | `NOT NULL` | Data wprowadzenia sprzętu do firmy |
| `data_ostatniego_przegladu` | `DATE` | `NOT NULL` | Data ostatniego przeglądu technicznego |
| `interwal_przegladu_dni` | `INT` | `NOT NULL`, `DEFAULT 180`, `CHECK (> 0)` | Maksymalny odstęp dni między przeglądami |

#### Tabela: `wypozyczenia`
| Atrybut | Typ danych (Dziedzina) | Ograniczenia | Opis |
| :--- | :--- | :--- | :--- |
| `id_wypozyczenia` | `SERIAL` (`INT`) | `PK`, `NOT NULL` | Unikalny numer umowy wypożyczenia |
| `id_klienta` | `INT` | `FK`, `NOT NULL` | Odwołanie do `klienci` |
| `id_pracownika` | `INT` | `FK`, `NOT NULL` | Pracownik wystawiający umowę (`pracownicy`) |
| `data_od` | `DATE` | `NOT NULL` | Data rozpoczęcia najmu |
| `data_do` | `DATE` | `NOT NULL`, `CHECK (data_do >= data_od)` | Planowana data zwrotu sprzętu |
| `data_rzeczywistego_zwrotu` | `DATE` | `NULL`, `CHECK (>= data_od)` | Faktyczna data oddania sprzętu |
| `pobrana_kaucja` | `NUMERIC(9,2)` | `NOT NULL`, `DEFAULT 0`, `CHECK (>= 0)` | Łączna pobrana kaucja (PLN) |
| `naliczona_kara` | `NUMERIC(9,2)` | `NOT NULL`, `DEFAULT 0`, `CHECK (>= 0)` | Kara za nieterminowy zwrot (wyliczana triggerem) |
| `status_wypozyczenia` | `VARCHAR(25)` | `NOT NULL`, `DEFAULT 'Aktywne'`, `CHECK IN ('Rezerwacja', 'Aktywne', 'Zakończone', 'Anulowane')` | Aktualny etap realizacji umowy |

#### Tabela: `pozycje_wypozyczenia`
| Atrybut | Typ danych (Dziedzina) | Ograniczenia | Opis |
| :--- | :--- | :--- | :--- |
| `id_wypozyczenia` | `INT` | `PK`, `FK`, `NOT NULL` | Odwołanie do `wypozyczenia` |
| `id_sprzetu` | `INT` | `PK`, `FK`, `NOT NULL` | Odwołanie do `sprzet` |
| `stawka_dobowa_w_dniu_najmu` | `NUMERIC(8,2)` | `NOT NULL`, `CHECK (> 0)` | Historyczna stawka dobowa z dnia umowy (PLN) |
| `uwagi_przy_zwrocie` | `VARCHAR(255)` | `NULL` | Adnotacje o stanie wizualnym/technicznym po zwrocie |

#### Tabela: `serwisy`
| Atrybut | Typ danych (Dziedzina) | Ograniczenia | Opis |
| :--- | :--- | :--- | :--- |
| `id_serwisu` | `SERIAL` (`INT`) | `PK`, `NOT NULL` | Unikalny numer zgłoszenia serwisowego |
| `id_sprzetu` | `INT` | `FK`, `NOT NULL` | Egzemplarz poddany serwisowi (`sprzet`) |
| `id_pracownika` | `INT` | `FK`, `NOT NULL` | Serwisant obsługujący zgłoszenie (`pracownicy`) |
| `data_przyjecia` | `DATE` | `NOT NULL`, `DEFAULT CURRENT_DATE` | Data przyjęcia sprzętu do serwisu |
| `data_zakonczenia` | `DATE` | `NULL`, `CHECK (>= data_przyjecia)` | Data zakończenia naprawy (`NULL` = trwa) |
| `typ_serwisu` | `VARCHAR(30)` | `NOT NULL`, `CHECK IN ('Przegląd okresowy', 'Naprawa gwarancyjna', 'Naprawa uszkodzenia')` | Rodzaj wykonywanej usługi serwisowej |
| `opis_usterki` | `TEXT` | `NOT NULL` | Szczegółowy opis problemu lub wykonanych czynności |
| `koszt_serwisu` | `NUMERIC(8,2)` | `NOT NULL`, `DEFAULT 0`, `CHECK (>= 0)` | Koszt części i robocizny (PLN) |
| `czy_wina_klienta` | `BOOLEAN` | `NOT NULL`, `DEFAULT FALSE` | Czy uszkodzenie powstało z winy najemcy |

#### Tabela: `zestawy_promocyjne`
| Atrybut | Typ danych (Dziedzina) | Ograniczenia | Opis |
| :--- | :--- | :--- | :--- |
| `id_zestawu` | `SERIAL` (`INT`) | `PK`, `NOT NULL` | Unikalny identyfikator zestawu |
| `nazwa_zestawu` | `VARCHAR(100)` | `NOT NULL`, `UNIQUE` | Nazwa handlowa pakietu |
| `opis_zestawu` | `TEXT` | `NULL` | Opis przeznaczenia zestawu |
| `cena_dobowa_pakietu` | `NUMERIC(9,2)` | `NOT NULL`, `CHECK (> 0)` | Promocyjna cena dobowa za cały pakiet (PLN) |
| `aktywny` | `BOOLEAN` | `NOT NULL`, `DEFAULT TRUE` | Czy zestaw jest dostępny w aktualnej ofercie |

#### Tabela: `elementy_zestawu`
| Atrybut | Typ danych (Dziedzina) | Ograniczenia | Opis |
| :--- | :--- | :--- | :--- |
| `id_zestawu` | `INT` | `PK`, `FK`, `NOT NULL` | Odwołanie do `zestawy_promocyjne` |
| `id_sprzetu` | `INT` | `PK`, `FK`, `NOT NULL` | Odwołanie do `sprzet` |

#### Tabela: `wypozyczenia_zestawow`
| Atrybut | Typ danych (Dziedzina) | Ograniczenia | Opis |
| :--- | :--- | :--- | :--- |
| `id_wypozyczenia` | `INT` | `PK`, `FK`, `NOT NULL` | Odwołanie do `wypozyczenia` |
| `id_zestawu` | `INT` | `PK`, `FK`, `NOT NULL` | Odwołanie do `zestawy_promocyjne` |
| `stawka_pakietu_w_dniu_najmu` | `NUMERIC(9,2)` | `NOT NULL`, `CHECK (> 0)` | Historyczna cena dobowa zestawu z dnia umowy |

---

### 9. Analiza zależności funkcyjnych i normalizacja tabel
<!-- 9. Analiza zależności funkcyjnych i normalizacja tabel (dekompozycja do
3NF ewentualnie BCNF): dokonanie sprawdzenia, czy tabele spełniają
warunki zakładanych postaci normalnych ( ew. dekompozycja w celu
normalizacji). -->
Projektowany schemat został poddany weryfikacji pod kątem spełnienia **pierwszej (1NF)**, **drugiej (2NF)**, **trzeciej postaci normalnej (3NF)** oraz **postaci Boyce'a-Codda (BCNF)**.

#### Weryfikacja 1NF
Warunkiem 1NF jest atomowość wartości wszystkich atrybutów oraz brak powtarzających się grup kolumn.
* W tabeli `klienci` i `pracownicy` imię oraz nazwisko są osobnymi atrybutami.
* W przypadku wypożyczeń wieloelementowych nie zastosowano list identyfikatorów po przecinku — wyodrębniono tabele asocjacyjne `pozycje_wypozyczenia`, `elementy_zestawu` oraz `wypozyczenia_zestawow`.
* Każda tabela posiada zdefiniowany klucz główny.
* **Wniosek:** Wszystkie tabele spełniają **1NF**.

#### Weryfikacja 2NF
Warunkiem 2NF jest spełnienie 1NF oraz brak częściowych zależności funkcyjnych atrybutów niekluczowych od części klucza złożonego.
* Tabele `kategorie_sprzetu`, `producenci`, `stany_techniczne`, `pracownicy`, `klienci`, `sprzet`, `wypozyczenia`, `serwisy` oraz `zestawy_promocyjne` posiadają **pojedynczy klucz główny** (`id_*`), więc automatycznie spełniają 2NF.
* W tabeli `pozycje_wypozyczenia` o kluczu złożonym `(id_wypozyczenia, id_sprzetu)` zachodzą zależności:
  * `{id_wypozyczenia, id_sprzetu} -> stawka_dobowa_w_dniu_najmu`
  * `{id_wypozyczenia, id_sprzetu} -> uwagi_przy_zwrocie`
  Oba atrybuty niekluczowe zależą od **całego** klucza złożonego (cena i uwagi mogą być inne dla różnych sprzętów na tej samej umowie oraz dla tego samego sprzętu na różnych umowach).
* Tabela `wypozyczenia_zestawow` wykazuje analogiczną pełną zależność `{id_wypozyczenia, id_zestawu} -> stawka_pakietu_w_dniu_najmu`.
* Tabela `elementy_zestawu` składa się wyłącznie z atrybutów kluczowych.
* **Wniosek:** Wszystkie tabele spełniają **2NF**.

#### Weryfikacja 3NF (Trzecia Postać Normalna)
Warunkiem 3NF jest spełnienie 2NF oraz brak zależności przechodnich (żaden atrybut niekluczowy nie może zależeć od innego atrybutu niekluczowego).
* **Analiza tabeli `sprzet`:** Gdyby nazwa kategorii, opis, nazwa producenta lub kraj pochodzenia znajdowały się bezpośrednio w tabeli `sprzet`, wystąpiłyby zależności przechodnie (`id_sprzetu -> id_producenta -> kraj_pochodzenia`). Zostały one wyeliminowane poprzez dekompozycję do tabel słownikowych `kategorie_sprzetu`, `producenci` oraz `stany_techniczne`.
* **Analiza tabeli `wypozyczenia`:** Dane osobowe klienta (np. `imie`, `nazwisko`, `pesel`) nie są duplikowane w tabeli `wypozyczenia` — wskazuje na nie wyłącznie klucz obcy `id_klienta`.
* **Każdy wyznacznik zależności funkcyjnej** we wszystkich tabelach (np. `id_klienta`, `pesel`, `nr_dowodu`, `email` w `klienci`; `id_sprzetu`, `numer_seryjny` w `sprzet`; `login_systemowy` w `pracownicy`) jest **nadkluczem** (kluczem kandydującym).
* **Wniosek:** Projektowany schemat bazy danych spełnia zarówno **3NF**.

#### Weryfikacja BCNF (postać Boyce'a-Codda)
Schemat spełnia **BCNF** wtedy i tylko wtedy, gdy dla każdej nietrywialnej zależności funkcyjnej $X \rightarrow Y$ zbiór $X$ jest **nadkluczem** relacji (w przeciwieństwie do 3NF nie dopuszcza się wyjątku, w którym $Y$ jest atrybutem kluczowym, a $X$ nie jest nadkluczem).

- **Tabele z pojedynczym kluczem głównym i kluczami alternatywnymi (`UNIQUE`):**
  - `klienci`: zbiór kluczy kandydujących to `{id_klienta}`, `{pesel}`, `{nr_dowodu}`, `{email}`. Każda nietrywialna zależność (np. `pesel -> imie, nazwisko, adres_zamieszkania`, `email -> id_klienta`) ma po lewej stronie nadklucz.
  - `pracownicy`: klucze kandydujące to `{id_pracownika}` oraz `{login_systemowy}` — oba wyznaczają pozostałe atrybuty.
  - `sprzet`: klucze kandydujące to `{id_sprzetu}` oraz `{numer_seryjny}` — oba determinują model, ceny, kaucję oraz powiązania ze słownikami.
  - `kategorie_sprzetu`, `producenci`, `stany_techniczne`, `zestawy_promocyjne`: atrybuty `nazwa_*` mają ograniczenie `UNIQUE`, więc są kluczami kandydującymi; zależności wychodzące z nich spełniają warunek BCNF.
  - `wypozyczenia`, `serwisy`: jedynym kluczem kandydującym jest odpowiednio `id_wypozyczenia` oraz `id_serwisu`, a atrybuty niekluczowe nie tworzą między sobą zależności funkcyjnych (np. `naliczona_kara` jest wyliczana/przechowywana jako wynik zdarzenia, nie determinuje `data_do` ani `id_klienta`).
- **Tabele asocjacyjne:**
  - `elementy_zestawu`: relacja wyłącznie kluczowa (`id_zestawu`, `id_sprzetu`) — brak nietrywialnych zależności między atrybutami niekluczowymi a częścią klucza.
  - `pozycje_wypozyczenia`, `wypozyczenia_zestawow`: atrybuty niekluczowe (`stawka_dobowa_w_dniu_najmu`, `uwagi_przy_zwrocie`, `stawka_pakietu_w_dniu_najmu`) zależą od pełnego klucza złożonego; nie zachodzi zależność odwrotna typu `stawka -> id_sprzetu` (stawka jest historyczna i nie identyfikuje jednoznacznie egzemplarza).
- **Wniosek:** W przyjętym modelu dziedzinowym wszystkie tabele spełniają **BCNF** (przy założeniu, że atrybuty `UNIQUE` pozostają unikalnymi identyfikatorami w całym cyklu życia rekordu).

---

### 10. Denormalizacja struktury tabel 

Schemat bazy danych został celowo zachowany w pełnej postaci **3NF / BCNF** bez wprowadzania agresywnej denormalizacji fizycznej, jednak w celu zachowania spójności historycznej danych księgowych zastosowano dwa świadome mechanizmy kontrolowanej redundancji:
1. **Zapis historycznych stawek (`stawka_dobowa_w_dniu_najmu` oraz `stawka_pakietu_w_dniu_najmu`):** Wartości te w chwili utworzenia umowy odpowiadają bieżącym cenom z tabel `sprzet` i `zestawy_promocyjne`. Przechowywanie ich w tabelach asocjacyjnych gwarantuje, że przyszła zmiana cennika nie zaburzy wyliczeń dla archiwalnych umów oraz raportów przychodowości.
2. **Przechowywanie kolumny `naliczona_kara` w tabeli `wypozyczenia`:** Wartość kary jest wartością wyliczalną (zależną od daty zwrotu i stawek pozycji), jednak jej fizyczne utrwalenie w momencie zwrotu przez wyzwalacz `trg_nalicz_kare_zwrotu` przyspiesza generowanie raportu klientów podwyższonego ryzyka (`widok_klienci_ryzyka`) oraz stanowi trwały dokument rozliczeniowy na moment zamknięcia umowy.

---

### 11. Zaprojektowanie operacji na danych

Poniżej zestawiono kwerendy SQL, funkcje, wyzwalacze oraz widoki realizujące wszystkie funkcje **`F01`–`F15`** zdefiniowane w rozdziale I (punkt 3).

#### Moduł ewidencji zasobów i kontrahentów (F01–F05)

```sql
-- F01: Dodanie nowego egzemplarza sprzętu i przegląd katalogu z nazwami ze słowników
INSERT INTO sprzet (
    id_kategorii, id_producenta, id_stanu, model, numer_seryjny,
    cena_dobowa, kaucja_zwrotna, data_zakupu, data_ostatniego_przegladu, interwal_przegladu_dni
) VALUES (
    1, 1, 1, 'Alpha A7 IV', 'SN-SONY-00124', 250.00, 1500.00, '2025-01-15', '2026-06-01', 180
);

SELECT s.id_sprzetu, k.nazwa_kategorii, p.nazwa_producenta, s.model,
       s.numer_seryjny, s.cena_dobowa, s.kaucja_zwrotna, st.nazwa_stanu
FROM sprzet s
JOIN kategorie_sprzetu k ON s.id_kategorii = k.id_kategorii
JOIN producenci p ON s.id_producenta = p.id_producenta
JOIN stany_techniczne st ON s.id_stanu = st.id_stanu
ORDER BY k.nazwa_kategorii, p.nazwa_producenta, s.model;

-- F02: Zarządzanie słownikami systemowymi
INSERT INTO kategorie_sprzetu (nazwa_kategorii, opis)
VALUES ('Aparaty bezlusterkowe', 'Korpusy pełnoklatkowe i APS-C');

INSERT INTO producenci (nazwa_producenta, kraj_pochodzenia)
VALUES ('Sony', 'Japonia');

INSERT INTO stany_techniczne (nazwa_stanu, czy_dostepny_do_wypozyczenia)
VALUES ('Sprawny', TRUE), ('W serwisie', FALSE), ('Wymaga przeglądu', TRUE), ('Wycofany', FALSE);

-- F03: Rejestracja i wyszukiwanie klienta
INSERT INTO klienci (imie, nazwisko, pesel, nr_dowodu, telefon, email, adres_zamieszkania)
VALUES ('Jan', 'Kowalski', '90010112345', 'ABC123456', '600700800', 'jan.kowalski@example.pl', 'ul. Długa 10, Kraków');

SELECT id_klienta, imie, nazwisko, pesel, telefon, email
FROM klienci
WHERE LOWER(nazwisko) LIKE LOWER('Kow%');

-- F04: Ewidencja pracownika oraz role bazodanowe i uprawnienia
INSERT INTO pracownicy (imie, nazwisko, stanowisko, login_systemowy, telefon)
VALUES ('Anna', 'Nowak', 'Kasjer', 'rola_kasjer', '500600700');

CREATE ROLE rola_kasjer LOGIN PASSWORD 'kasjer_haslo';
CREATE ROLE rola_serwisant LOGIN PASSWORD 'serwis_haslo';
CREATE ROLE rola_administrator LOGIN PASSWORD 'admin_haslo' SUPERUSER;

GRANT CONNECT ON DATABASE wypozyczalnia TO rola_kasjer, rola_serwisant;
GRANT USAGE ON SCHEMA public TO rola_kasjer, rola_serwisant;

GRANT SELECT ON sprzet, kategorie_sprzetu, producenci, stany_techniczne,
                zestawy_promocyjne, elementy_zestawu TO rola_kasjer;
GRANT SELECT, INSERT, UPDATE ON klienci, wypozyczenia, pozycje_wypozyczenia,
                                wypozyczenia_zestawow TO rola_kasjer;
GRANT USAGE, SELECT ON ALL SEQUENCES IN SCHEMA public TO rola_kasjer;

GRANT SELECT ON sprzet, kategorie_sprzetu, producenci, stany_techniczne TO rola_serwisant;
GRANT UPDATE (id_stanu, data_ostatniego_przegladu) ON sprzet TO rola_serwisant;
GRANT SELECT, INSERT, UPDATE ON serwisy TO rola_serwisant;
GRANT USAGE, SELECT ON ALL SEQUENCES IN SCHEMA public TO rola_serwisant;

-- F05: Tworzenie zestawu promocyjnego i przypisywanie sprzętu
INSERT INTO zestawy_promocyjne (nazwa_zestawu, opis_zestawu, cena_dobowa_pakietu)
VALUES ('Zestaw Reportażowy PRO', 'Body pełnoklatkowe + jasny obiektyw zoom', 340.00);

INSERT INTO elementy_zestawu (id_zestawu, id_sprzetu)
VALUES (1, 1);
```

#### Moduł obsługi wypożyczeń i walidacji (F06–F09)

```sql
-- F06: Utworzenie nagłówka wypożyczenia
INSERT INTO wypozyczenia (id_klienta, id_pracownika, data_od, data_do, pobrana_kaucja, status_wypozyczenia)
VALUES (1, 1, '2026-12-20', '2026-12-23', 1500.00, 'Aktywne');

-- F07: Dodanie pozycji sprzętu i zestawu do umowy (z zachowaniem aktualnej stawki)
INSERT INTO pozycje_wypozyczenia (id_wypozyczenia, id_sprzetu, stawka_dobowa_w_dniu_najmu)
SELECT 1, id_sprzetu, cena_dobowa FROM sprzet WHERE id_sprzetu = 1;

INSERT INTO wypozyczenia_zestawow (id_wypozyczenia, id_zestawu, stawka_pakietu_w_dniu_najmu)
SELECT 1, id_zestawu, cena_dobowa_pakietu FROM zestawy_promocyjne WHERE id_zestawu = 1;

-- F08: Wyzwalacz blokujący wypożyczenie sprzętu w serwisie lub w kolizyjnym terminie
CREATE OR REPLACE FUNCTION sprawdz_dostepnosc_sprzetu()
RETURNS TRIGGER AS $$
DECLARE
    v_czy_dostepny BOOLEAN;
    v_data_od DATE;
    v_data_do DATE;
    v_kolizje INT;
BEGIN
    SELECT st.czy_dostepny_do_wypozyczenia INTO v_czy_dostepny
    FROM sprzet s
    JOIN stany_techniczne st ON s.id_stanu = st.id_stanu
    WHERE s.id_sprzetu = NEW.id_sprzetu;

    IF NOT v_czy_dostepny THEN
        RAISE EXCEPTION 'Wybrany sprzęt (ID: %) jest obecnie niedostępny (w serwisie lub wycofany)!', NEW.id_sprzetu;
    END IF;

    SELECT data_od, data_do INTO v_data_od, v_data_do
    FROM wypozyczenia WHERE id_wypozyczenia = NEW.id_wypozyczenia;

    SELECT COUNT(*) INTO v_kolizje
    FROM pozycje_wypozyczenia pw
    JOIN wypozyczenia w ON pw.id_wypozyczenia = w.id_wypozyczenia
    WHERE pw.id_sprzetu = NEW.id_sprzetu
      AND w.id_wypozyczenia <> NEW.id_wypozyczenia
      AND w.status_wypozyczenia IN ('Rezerwacja', 'Aktywne')
      AND (w.data_od, COALESCE(w.data_rzeczywistego_zwrotu, w.data_do)) OVERLAPS (v_data_od, v_data_do);

    IF v_kolizje > 0 THEN
        RAISE EXCEPTION 'Sprzęt (ID: %) jest już zarezerwowany lub wypożyczony w wybranym terminie!', NEW.id_sprzetu;
    END IF;

    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_waliduj_pozycje_wypozyczenia
BEFORE INSERT OR UPDATE ON pozycje_wypozyczenia
FOR EACH ROW EXECUTE FUNCTION sprawdz_dostepnosc_sprzetu();

-- F09: Wyzwalacz naliczający karę przy zwrocie po terminie (150% stawki dobowej za każdy dzień)
CREATE OR REPLACE FUNCTION oblicz_kare_za_przetrzymanie()
RETURNS TRIGGER AS $$
DECLARE
    v_dni_opoznienia INT;
    v_suma_stawek NUMERIC(9,2);
BEGIN
    IF NEW.data_rzeczywistego_zwrotu IS NOT NULL AND OLD.data_rzeczywistego_zwrotu IS NULL THEN
        NEW.status_wypozyczenia := 'Zakończone';
        v_dni_opoznienia := NEW.data_rzeczywistego_zwrotu - NEW.data_do;

        IF v_dni_opoznienia > 0 THEN
            SELECT COALESCE(SUM(stawka_dobowa_w_dniu_najmu), 0) INTO v_suma_stawek
            FROM pozycje_wypozyczenia
            WHERE id_wypozyczenia = NEW.id_wypozyczenia;

            NEW.naliczona_kara := v_dni_opoznienia * v_suma_stawek * 1.5;
        END IF;
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_nalicz_kare_zwrotu
BEFORE UPDATE ON wypozyczenia
FOR EACH ROW EXECUTE FUNCTION oblicz_kare_za_przetrzymanie();

-- Przykładowa rejestracja zwrotu (uruchamia trigger F09)
UPDATE wypozyczenia
SET data_rzeczywistego_zwrotu = '2026-12-25'
WHERE id_wypozyczenia = 1;
```

#### Moduł serwisowy (F10–F11)

```sql
-- F10: Przyjęcie sprzętu do serwisu
INSERT INTO serwisy (id_sprzetu, id_pracownika, typ_serwisu, opis_usterki, koszt_serwisu, czy_wina_klienta)
VALUES (1, 1, 'Przegląd okresowy', 'Czyszczenie matrycy i kalibracja autofokusa', 200.00, FALSE);

-- F11: Wyzwalacz automatycznie synchronizujący stan techniczny sprzętu z tabelą serwisy
CREATE OR REPLACE FUNCTION synchronizuj_stan_sprzetu_z_serwisem()
RETURNS TRIGGER AS $$
DECLARE
    v_id_stanu_serwis INT;
    v_id_stanu_sprawny INT;
BEGIN
    SELECT id_stanu INTO v_id_stanu_serwis FROM stany_techniczne WHERE nazwa_stanu = 'W serwisie';
    SELECT id_stanu INTO v_id_stanu_sprawny FROM stany_techniczne WHERE nazwa_stanu = 'Sprawny';

    IF NEW.data_zakonczenia IS NULL THEN
        UPDATE sprzet SET id_stanu = v_id_stanu_serwis WHERE id_sprzetu = NEW.id_sprzetu;
    ELSE
        UPDATE sprzet
        SET id_stanu = v_id_stanu_sprawny,
            data_ostatniego_przegladu = NEW.data_zakonczenia
        WHERE id_sprzetu = NEW.id_sprzetu;
    END IF;
    RETURN NEW;
END;
$$ LANGUAGE plpgsql;

CREATE TRIGGER trg_synchronizuj_serwis
AFTER INSERT OR UPDATE ON serwisy
FOR EACH ROW EXECUTE FUNCTION synchronizuj_stan_sprzetu_z_serwisem();
```

#### Moduł raportowania i analityki (F12–F15)

```sql
-- F12: Raport najbardziej dochodowego sprzętu (przychód > 500 zł)
CREATE OR REPLACE VIEW widok_dochodowosc_sprzetu AS
SELECT
    s.id_sprzetu,
    p.nazwa_producenta || ' ' || s.model AS nazwa_sprzetu,
    s.numer_seryjny,
    COUNT(pw.id_wypozyczenia) AS liczba_wypozyczen,
    COALESCE(SUM((COALESCE(w.data_rzeczywistego_zwrotu, w.data_do) - w.data_od + 1)
                 * pw.stawka_dobowa_w_dniu_najmu), 0) AS laczny_przychod
FROM sprzet s
JOIN producenci p ON s.id_producenta = p.id_producenta
LEFT JOIN pozycje_wypozyczenia pw ON s.id_sprzetu = pw.id_sprzetu
LEFT JOIN wypozyczenia w ON pw.id_wypozyczenia = w.id_wypozyczenia
                        AND w.status_wypozyczenia <> 'Anulowane'
GROUP BY s.id_sprzetu, p.nazwa_producenta, s.model, s.numer_seryjny
HAVING COALESCE(SUM((COALESCE(w.data_rzeczywistego_zwrotu, w.data_do) - w.data_od + 1)
                    * pw.stawka_dobowa_w_dniu_najmu), 0) > 500
ORDER BY laczny_przychod DESC;

-- F13: Raport klientów podwyższonego ryzyka (minimum 2 naliczone kary)
CREATE OR REPLACE VIEW widok_klienci_ryzyka AS
SELECT
    k.id_klienta,
    k.imie || ' ' || k.nazwisko AS klient,
    k.telefon,
    COUNT(w.id_wypozyczenia) AS liczba_opoznien,
    SUM(w.naliczona_kara) AS suma_kar
FROM klienci k
JOIN wypozyczenia w ON k.id_klienta = w.id_klienta
WHERE w.naliczona_kara > 0
GROUP BY k.id_klienta, k.imie, k.nazwisko, k.telefon
HAVING COUNT(w.id_wypozyczenia) >= 2
ORDER BY suma_kar DESC;

-- F14: Raport sprzętu wymagającego przeglądu okresowego
CREATE OR REPLACE VIEW widok_sprzet_do_przegladu AS
SELECT
    s.id_sprzetu,
    k.nazwa_kategorii,
    p.nazwa_producenta || ' ' || s.model AS nazwa_sprzetu,
    s.numer_seryjny,
    s.data_ostatniego_przegladu,
    (s.data_ostatniego_przegladu + s.interwal_przegladu_dni) AS termin_przegladu,
    CURRENT_DATE - (s.data_ostatniego_przegladu + s.interwal_przegladu_dni) AS dni_po_terminie
FROM sprzet s
JOIN kategorie_sprzetu k ON s.id_kategorii = k.id_kategorii
JOIN producenci p ON s.id_producenta = p.id_producenta
WHERE (s.data_ostatniego_przegladu + s.interwal_przegladu_dni) <= CURRENT_DATE;

-- F15: Raport aktywnych wypożyczeń oraz kosztów serwisowych w podziale na kategorie
CREATE OR REPLACE VIEW widok_aktywne_wypozyczenia AS
SELECT
    w.id_wypozyczenia,
    k.imie || ' ' || k.nazwisko AS klient,
    k.telefon,
    w.data_od,
    w.data_do,
    COUNT(pw.id_sprzetu) AS liczba_pozycji,
    w.pobrana_kaucja
FROM wypozyczenia w
JOIN klienci k ON w.id_klienta = k.id_klienta
LEFT JOIN pozycje_wypozyczenia pw ON w.id_wypozyczenia = pw.id_wypozyczenia
WHERE w.status_wypozyczenia = 'Aktywne'
GROUP BY w.id_wypozyczenia, k.imie, k.nazwisko, k.telefon, w.data_od, w.data_do, w.pobrana_kaucja;

CREATE OR REPLACE VIEW widok_koszty_serwisu_kategorie AS
SELECT
    k.nazwa_kategorii,
    COUNT(sr.id_serwisu) AS liczba_napraw,
    COALESCE(SUM(sr.koszt_serwisu), 0) AS laczny_koszt_serwisu
FROM kategorie_sprzetu k
LEFT JOIN sprzet s ON k.id_kategorii = s.id_kategorii
LEFT JOIN serwisy sr ON s.id_sprzetu = sr.id_sprzetu
GROUP BY k.nazwa_kategorii
ORDER BY laczny_koszt_serwisu DESC;
```