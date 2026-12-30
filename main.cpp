#include <wx/wx.h>
#include <pqxx/pqxx>

#include <iostream>

class OknoGlowne : public wxFrame {
public:
    OknoGlowne() : wxFrame(nullptr, wxID_ANY, "Wypożyczalnia Sprzętu - Test", wxDefaultPosition, wxSize(450, 250)) {
        auto* panel = new wxPanel(this);
        auto* przycisk = new wxButton(panel, wxID_ANY, "Testuj połączenie z PostgreSQL", wxPoint(20, 20));

        przycisk->Bind(wxEVT_BUTTON, &OknoGlowne::OnTestPolaczenia, this);
    }

private:
    void OnTestPolaczenia(wxCommandEvent&) {
        try {
            pqxx::connection polaczenie("dbname=wypozyczalnia user=wojciech password=projektBD host=127.0.0.1 port=5432");
            
            if (polaczenie.is_open()) {
                pqxx::work transakcja(polaczenie);
                pqxx::result wynik = transakcja.exec("SELECT version();");
                transakcja.commit();

                wxString wersja = wxString::FromUTF8(wynik[0][0].c_str());
                wxMessageBox(wxString::FromUTF8("Połączono pomyślnie!\n\n") + wersja, "Sukces", wxOK | wxICON_INFORMATION);
                // std::cout<< "sekces\n";
            }
        } catch (const std::exception& e) {
            wxMessageBox(wxString::FromUTF8(e.what()), "Błąd bazy danych", wxOK | wxICON_ERROR);
        }
    }
};

class Aplikacja : public wxApp {
public:
    bool OnInit() override {
        auto* okno = new OknoGlowne();
        okno->Show(true);
        return true;
    }
};

wxIMPLEMENT_APP(Aplikacja);

/*
3. System zarządzania wypożyczalnią sprzętu filmowego i fotograficznego
Klasyczny model wypożyczalni wzbogacony o kwestie serwisowe i kaucje, co daje dużo pola do popisu przy triggerach.

Główne encje (tabele): Sprzet, Klienci, Wypozyczenia, Pozycje_Wypozyczenia, Serwisy, Pracownicy (+ słowniki: Kategorie_Sprzetu, Producenci, Stany_Techniczne).

Relacje:

1:N: Klienci – Wypozyczenia, Sprzet – Serwisy.

N:M: Wypozyczenia – Sprzet (jedno wypożyczenie obejmuje np. body aparatu, 2 obiektywy i statyw; ten sam sprzęt jest wypożyczany wielokrotnie w różnym czasie).

Logika pod ocenę 4.0 / 5.0:

Wyzwalacze i walidacja: Blokada wypożyczenia sprzętu znajdującego się aktualnie w serwisie lub już wypożyczonego w nakładającym się terminie; automatyczne naliczanie kary za przetrzymanie przy uzupełnianiu data_rzeczywistego_zwrotu.

Widoki i raporty: Najbardziej dochodowy sprzęt (SUM przychodów per egzemplarz), klienci z zaległościami lub częstymi uszkodzeniami (HAVING COUNT(*) > 2), raport sprzętu wymagającego przeglądu okresowego.

Rozbudowa na 5.0: Moduł Zestawy_Promocyjne (pakiety sprzętu w niższej cenie) oraz role bazy danych: serwisant, kasjer, administrator.






Przydatne komendy wewnątrz: \dt – lista tabel, \dv – lista widoków, \i plik.sql – wykonanie skryptu z pliku, \q – wyjście).



*/