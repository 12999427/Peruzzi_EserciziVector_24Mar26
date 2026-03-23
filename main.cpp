#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <algorithm>
#include <numeric>

using namespace std;

void printVecInt(const vector<int>& v, const string& label = "") {
    if (!label.empty()) cout << label;
    cout << "[ ";
    for (int x : v) cout << x << " ";
    cout << "]" << endl;
}

void printVecStr(const vector<string>& v, const string& label = "") {
    if (!label.empty()) cout << label;
    cout << "[ ";
    for (const auto& s : v) cout << s << " ";
    cout << "]" << endl;
}

void printVecChar(const vector<char>& v, const string& label = "") {
    if (!label.empty()) cout << label;
    cout << "[ ";
    for (char c : v) cout << c << " ";
    cout << "]" << endl;
}

string nomeRandom() {
    static const string nomi[] = {
        "Micio","Fuffy","Marta","Leo","Mao","Birba",
        "Felix","Mina","Tom","Milo","Pallino","Morgan"
    };
    return nomi[rand() % 12];
}

void main1() {
    cout << "=== ES.1 - Zombie in fila ===" << endl;
    vector<int> zombies = {20, 15, 30, 10, 25, 8};
    int round = 0;

    printVecInt(zombies, "Inizio: ");

    while (zombies.size() > 1) {
        round++;

        for (int i = 0; i + 1 < (int)zombies.size(); i++) {
            zombies[i + 1] -= zombies[i] / 2;
        }

        vector<int> vivi;
        for (int z : zombies) {
            if (z > 0) vivi.push_back(z);
        }
        zombies = vivi;
        printVecInt(zombies, "Round " + to_string(round) + ": ");
    }

    if (zombies.empty())
        cout << "Nessun sopravvissuto!" << endl;
    else
        cout << "Vincitore con forza " << zombies[0] << endl;
    cout << endl;
}

void main2() {
    cout << "=== ES.2 - Lotteria maledetta ===" << endl;
    vector<int> biglietti;
    for (int i = 0; i < 15; i++)
        biglietti.push_back(rand() % 100 + 1);

    printVecInt(biglietti, "Inizio: ");
    int iterazione = 0;

    while ((int)biglietti.size() <= 50) {
        iterazione++;
        bool trovato = false;

        for (int i = 0; i < (int)biglietti.size(); i++) {
            if (biglietti[i] % 7 == 0) {
                biglietti.erase(biglietti.begin() + i);

                vector<int> nuovo;
                for (int b : biglietti) {
                    nuovo.push_back(b);
                    if (b % 2 == 0) nuovo.push_back(b);
                }
                biglietti = nuovo;
                trovato = true;
                break;

            }
        }
        if (!trovato) break;

        if (iterazione > 200) {

            cout << "(interrotto dopo 200 iterazioni)" << endl;
            break;
        }
    }

    cout << "Dimensione finale: " << biglietti.size() << endl;
    printVecInt(biglietti, "Vettore finale: ");
    cout << endl;
}

void main3() {
    cout << "=== ES.3 - Autostrada dei gatti ===" << endl;
    vector<string> gatti = {"Felix", "Micio", "Tom", "Mina", "Leo"};

    for (int sec = 1; sec <= 10; sec++) {

        string ultimo = gatti.back();
        for (int i = (int)gatti.size() - 1; i > 0; i--)
            gatti[i] = gatti[i - 1];
        gatti[0] = ultimo;

        if (!gatti.empty() && gatti.back()[0] == 'M') {
            gatti.insert(gatti.begin(), nomeRandom());
        }
        printVecStr(gatti, "Sec " + to_string(sec) + ": ");
    }
    cout << endl;
}

void main4() {
    cout << "=== ES.4 - Frullatore di numeri ===" << endl;
    vector<int> numeri(10);

    cout << "Inserisci 10 numeri: ";
    for (int i = 0; i < 10; i++)
        cin >> numeri[i];

    printVecInt(numeri, "Originale: ");

    for (int r = 0; r < 20; r++) {
        int a = rand() % 10;
        int b = rand() % 10;
        swap(numeri[a], numeri[b]);
    }

    printVecInt(numeri, "Mescolato: ");

    int somma = 0;
    for (int n : numeri) somma += n;
    cout << "Somma: " << somma << endl << endl;
}

void main5() {
    cout << "=== ES.5 - Robot saltellante ===" << endl;
    vector<int> robot = {1, 3, 5, 2, 7, 4};
    int round = 0;

    printVecInt(robot, "Inizio: ");

    while (robot.size() > 1) {
        round++;

        for (int i = 0; i < (int)robot.size(); i++)
            robot[i] += robot[i];

        vector<int> sopravvissuti;
        for (int i = 0; i < (int)robot.size(); i++) {
            bool collisione = false;
            for (int j = 0; j < (int)robot.size(); j++) {
                if (i != j && robot[i] == robot[j]) {
                    collisione = true;
                    break;
                }
            }
            if (!collisione) sopravvissuti.push_back(robot[i]);
        }
        robot = sopravvissuti;
        printVecInt(robot, "Round " + to_string(round) + ": ");

        if (round > 50) {
            cout << "(interrotto - nessuna collisione)" << endl;
            break;
        }
    }

    if (robot.empty()) cout << "Nessun robot rimasto!" << endl;
    else if (robot.size() == 1) cout << "Vincitore in posizione " << robot[0] << endl;
    cout << endl;
}

void main6() {
    cout << "=== ES.6 - Scimmie che rubano banane ===" << endl;
    vector<int> mucchi = {50, 30, 80, 20, 60};
    int totaleRubate = 0;
    int round = 0;

    printVecInt(mucchi, "Inizio: ");

    while (!mucchi.empty()) {
        round++;
        int idx = rand() % mucchi.size();
        int prese = mucchi[idx] / 2;
        if (prese == 0 && mucchi[idx] > 0) prese = 1;

        mucchi[idx] -= prese;
        totaleRubate += prese;

        vector<int> rimasti;
        for (int m : mucchi)
            if (m > 0) rimasti.push_back(m);
        mucchi = rimasti;

        if (round <= 20 || mucchi.empty())
            printVecInt(mucchi, "Round " + to_string(round) + ": ");
    }

    cout << "Banane rubate in totale: " << totaleRubate << endl << endl;
}

void main7() {
    cout << "=== ES.7 - Giostra dei colori ===" << endl;
    vector<char> colori;
    for (int i = 0; i < 20; i++)
        colori.push_back('A' + rand() % 26);

    int round = 0;
    printVecChar(colori, "Inizio: ");

    while ((int)colori.size() > 10) {
        round++;

        if (colori.size() >= 2) {
            int a = rand() % colori.size();
            int b = rand() % colori.size();
            swap(colori[a], colori[b]);
        }

        bool rimosso = true;
        while (rimosso) {
            rimosso = false;
            for (int i = 0; i + 2 < (int)colori.size(); i++) {
                if (colori[i] == colori[i+1] && colori[i+1] == colori[i+2]) {
                    char c = colori[i];

                    int j = i;
                    while (j < (int)colori.size() && colori[j] == c) j++;
                    colori.erase(colori.begin() + i, colori.begin() + j);
                    rimosso = true;
                    break;
                }
            }
        }
        printVecChar(colori, "Round " + to_string(round) + ": ");

        if (round > 500) {
            cout << "(interrotto)" << endl;
            break;
        }
    }
    cout << "Colori rimasti: " << colori.size() << endl << endl;
}

void main8() {
    cout << "=== ES.8 - Mostri con mutazioni ===" << endl;
    vector<int> mostri = {10, 8, 15, 5, 12};
    int round = 0;

    printVecInt(mostri, "Inizio: ");

    bool cambiato = true;
    while (cambiato && !mostri.empty()) {
        round++;
        vector<int> nuovo = mostri;

        for (int i = 0; i < (int)mostri.size(); i++) {
            nuovo[i] = mostri[i] * 2;
        }
        for (int i = 1; i < (int)mostri.size(); i++) {
            nuovo[i - 1] -= mostri[i] / 3;

        }

        vector<bool> esploso(nuovo.size(), false);
        for (int i = 0; i < (int)nuovo.size(); i++) {
            if (nuovo[i] > 100) {
                esploso[i] = true;
                if (i > 0) esploso[i - 1] = true;
                if (i + 1 < (int)nuovo.size()) esploso[i + 1] = true;
            }
        }

        vector<int> sopravvissuti;
        for (int i = 0; i < (int)nuovo.size(); i++) {
            if (!esploso[i] && nuovo[i] > 0) sopravvissuti.push_back(nuovo[i]);
        }

        cambiato = (sopravvissuti != mostri);
        mostri = sopravvissuti;
        printVecInt(mostri, "Round " + to_string(round) + ": ");

        if (round > 100) {
            cout << "(interrotto)" << endl;
            break;
        }
    }

    if (mostri.empty()) cout << "Tutti esplosi!" << endl;
    else cout << "Stato stabile raggiunto." << endl;
    cout << endl;
}

void main9() {
    cout << "=== ES.9 - Fila degli scherzi ===" << endl;
    vector<string> persone = {"Anna","Luca","Marco","Sara","Elena","Dario"};
    vector<int> scherziConsec(persone.size(), 0);
    int round = 0;

    printVecStr(persone, "Inizio: ");

    while (persone.size() > 1) {
        round++;
        int autore = rand() % persone.size();
        int vittima;
        do { vittima = rand() % persone.size(); } while (vittima == autore);

        cout << "Round " << round << ": " << persone[autore]
             << " fa scherzo a " << persone[vittima] << endl;

        for (int i = 0; i < (int)persone.size(); i++) {
            if (i == vittima) scherziConsec[i]++;
            else scherziConsec[i] = 0;

        }

        for (int i = (int)persone.size() - 1; i >= 0; i--) {
            if (scherziConsec[i] >= 3) {
                cout << "  >> " << persone[i] << " eliminato!" << endl;
                persone.erase(persone.begin() + i);
                scherziConsec.erase(scherziConsec.begin() + i);
            }
        }

        if (round > 200) {
            cout << "(interrotto)" << endl;
            break;
        }
    }

    if (persone.empty()) cout << "Nessun sopravvissuto!" << endl;
    else cout << "Vincitore: " << persone[0] << endl;
    cout << endl;
}

void main10() {
    cout << "=== ES.10 - Matrice a vettore ===" << endl;
    vector<vector<int>> matrice(5, vector<int>(5));

    cout << "Matrice originale:" << endl;
    for (int r = 0; r < 5; r++) {
        cout << "  ";
        for (int c = 0; c < 5; c++) {
            matrice[r][c] = rand() % 10 + 1;
            cout << matrice[r][c] << " ";
        }
        cout << endl;
    }

    cout << "\nDopo trasformazione:" << endl;
    for (int r = 0; r < 5; r++) {
        vector<int> riga;
        int sommaPari = 0;

        for (int val : matrice[r]) {
            if (val % 2 == 0) {
                riga.push_back(val);
                sommaPari += val;
            }
        }
        riga.push_back(sommaPari);
        printVecInt(riga, "  Riga " + to_string(r) + ": ");
    }
    cout << endl;
}

int main() {
    srand(time(0));

    int numEsercizio;
    cout << "Scegli esercizio (1-10, 0 per tutti): ";
    cin >> numEsercizio;

    if (numEsercizio == 0) {
        main1(); main2(); main3();

        cout << "=== ES.4 saltato (richiede input) ===" << endl << endl;
        main5(); main6(); main7(); main8(); main9(); main10();
    } else {
        switch (numEsercizio) {
            case 1:  main1();  break;
            case 2:  main2();  break;
            case 3:  main3();  break;
            case 4:  main4();  break;
            case 5:  main5();  break;
            case 6:  main6();  break;
            case 7:  main7();  break;
            case 8:  main8();  break;
            case 9:  main9();  break;
            case 10: main10(); break;
            default: cout << "Esercizio non valido!" << endl;
        }
    }

    return 0;
}