#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <sstream>

using namespace std;

// Struct pentru a defini un profesor
struct Profesor {
    string nume;
    vector<int> restrictiiZile; // Zile in care profesorul nu poate preda
    vector<int> restrictiiOre;  // Orele in care profesorul nu poate preda

    Profesor(string nume, vector<int> zile, vector<int> ore)
        : nume(nume), restrictiiZile(zile), restrictiiOre(ore) {}
};

// Struct pentru a defini un curs
struct Curs {
    string nume;
    Profesor* profesor;
    string tip; // Prelegere, seminar etc.

    Curs(string nume, Profesor* profesor, string tip)
        : nume(nume), profesor(profesor), tip(tip) {}
};

// Struct pentru a defini o sala
struct Sala {
    string nume;
    int capacitate;

    Sala(string nume, int capacitate)
        : nume(nume), capacitate(capacitate) {}
};

// Struct pentru evenimentele din orar
struct Eveniment {
    Curs* curs;
    Sala* sala;
    int zi;
    int ora;

    Eveniment(Curs* curs, Sala* sala, int zi, int ora)
        : curs(curs), sala(sala), zi(zi), ora(ora) {}
};

// Structura orarului
struct Orar {
    vector<Eveniment> evenimente;

    // Verifica daca un eveniment poate fi adaugat in orar
    bool verifica_constrangeri(Curs* curs, Sala* sala, int zi, int ora) {
        // Verifica restrictiile profesorului
        Profesor* profesor = curs->profesor;
        if (find(profesor->restrictiiZile.begin(), profesor->restrictiiZile.end(), zi) != profesor->restrictiiZile.end()) {
            //cout << "Profesorul " << profesor->nume << " nu poate preda in ziua " << zi << endl;
            return false;
        }
        if (find(profesor->restrictiiOre.begin(), profesor->restrictiiOre.end(), ora) != profesor->restrictiiOre.end()) {
           // cout << "Profesorul " << profesor->nume << " nu poate preda la ora " << ora << endl;
            return false;
        }

        // Verifica daca sala este deja ocupata la ora respectiva
        for (auto& ev : evenimente) {
            if (ev.sala == sala && ev.zi == zi && ev.ora == ora) {
                cout << "Sala " << sala->nume << " este deja ocupata in ziua " << zi << " la ora " << ora << endl;
                return false;
            }
        }

        return true;
    }

    // Adauga un eveniment in orar
    void adauga_eveniment(Curs* curs, Sala* sala, int zi, int ora) {
        if (verifica_constrangeri(curs, sala, zi, ora)) {
            evenimente.push_back(Eveniment(curs, sala, zi, ora));
            cout << "Adaugat eveniment: Curs " << curs->nume << ", Profesor " << curs->profesor->nume
                << ", Sala " << sala->nume << ", Zi " << zi << ", Ora " << ora << endl;
        }
    }

    // Afisare orar
    void afisare_orar() {
        cout << "\nOrar final:\n";
        for (auto& ev : evenimente) {
            cout << "Curs: " << ev.curs->nume
                << ", Profesor: " << ev.curs->profesor->nume
                << ", Sala: " << ev.sala->nume
                << ", Zi: " << ev.zi
                << ", Ora: " << ev.ora << endl;
        }
    }
};

// Backtracking pentru a incerca toate combinatiile valide de evenimente
bool backtracking(Orar& orar, vector<Curs*>& cursuri, vector<Sala*>& sali, vector<int>& zile, vector<int>& ore, int index) {
    if (index == cursuri.size()) {
        return true; // Toate cursurile au fost programate
    }

    Curs* curs = cursuri[index];
    for (Sala* sala : sali) {
        for (int zi : zile) {
            for (int ora : ore) {
                if (orar.verifica_constrangeri(curs, sala, zi, ora)) {
                    orar.adauga_eveniment(curs, sala, zi, ora);
                    if (backtracking(orar, cursuri, sali, zile, ore, index + 1)) {
                        return true;
                    }
                    // Daca nu a functionat, eliminam evenimentul si continuam cu alte combinatii
                    orar.evenimente.pop_back();
                }
            }
        }
    }

    return false; // Nu exista o solutie valida
}

// Functie pentru a converti un sir de caractere intr-un vector de intregi
vector<int> parse_to_int_vector(const string& input) {
    vector<int> output;
    stringstream ss(input);
    int num;
    while (ss >> num) {
        output.push_back(num);
        if (ss.peek() == ',') {
            ss.ignore();
        }
    }
    return output;
}

int main() {
    // Citim restrictiile de la tastatura pentru fiecare profesor
    string inputZileProf1, inputOreProf1, inputZileProf2, inputOreProf2;

    // Profesorul 1
    cout << "Introduceti zilele indisponibile pentru Profesorul 1 (separate prin virgula, ex: 1,2): ";
    getline(cin, inputZileProf1);
    cout << "Introduceti orele indisponibile pentru Profesorul 1 (separate prin virgula, ex: 9,10): ";
    getline(cin, inputOreProf1);

    // Profesorul 2
    cout << "Introduceti zilele indisponibile pentru Profesorul 2 (separate prin virgula, ex: 1,2): ";
    getline(cin, inputZileProf2);
    cout << "Introduceti orele indisponibile pentru Profesorul 2 (separate prin virgula, ex: 9,10): ";
    getline(cin, inputOreProf2);

    // Preluare restrictii de la tastatura
    vector<int> zile_prof1 = parse_to_int_vector(inputZileProf1);
    vector<int> ore_prof1 = parse_to_int_vector(inputOreProf1);
    vector<int> zile_prof2 = parse_to_int_vector(inputZileProf2);
    vector<int> ore_prof2 = parse_to_int_vector(inputOreProf2);

    // Definirea profesorilor cu restrictii
    Profesor profesor1("Prof1", zile_prof1, ore_prof1);
    Profesor profesor2("Prof2", zile_prof2, ore_prof2);

    // Definirea cursurilor
    Curs curs1("AI", &profesor1, "Laborator");
    Curs curs2("ML", &profesor2, "Seminar");

    // Definirea salilor
    Sala sala1("A101", 30);
    Sala sala2("A102", 25);

    // Vectori pentru cursuri si sali
    vector<Curs*> cursuri = { &curs1, &curs2 };
    vector<Sala*> sali = { &sala1, &sala2 };

    // Zilele si orele disponibile (de exemplu, 1 = luni, 2 = marti, etc.)
    vector<int> zile = { 1, 2, 3, 4, 5 }; // Luni - Vineri
    vector<int> ore = { 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19 }; // Orele disponibile

    // Crearea orarului
    Orar orar;

    // Apelarea functiei de backtracking pentru a genera un orar valid
    if (backtracking(orar, cursuri, sali, zile, ore, 0)) {
        orar.afisare_orar();
    }
    else {
        cout << "Nu s-a putut genera un orar care sa respecte toate restrictiile.\n";
    }

    return 0;
}
