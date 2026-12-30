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
* **F05 – Zarządzanie zestawami promocyjnymi (rozszerzenie):** Tworzenie pakietów łączących wiele egzemplarzy sprzętu w jednej obniżonej cenie dobowej oraz przypisywanie konkretnego sprzętu do zestawów.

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

# Diagram ERD

![tu powinien być diagram ERD](ERD.png)
