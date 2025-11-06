#include <iostream>
#include <string>
#include <vector>
using namespace std;


class SortieAudio {
public:
    virtual void ouvrir() = 0;
    virtual void jouer(const std::string& son) = 0;
    virtual void fermer() = 0;

    virtual ~SortieAudio() { 
        cout << "Destruction de SortieAudio" << endl;
    }
};


class HautParleur : public SortieAudio {
public:
    void ouvrir() override {
        cout << "Haut-parleur ouvert" << endl;
    }

    void jouer(const string& son) override {
        cout << "Haut-parleur joue : " << son << endl;
    }

    void fermer() override {
        cout << "Haut-parleur fermé" << endl;
    }

    ~HautParleur() override {
        cout << "Destruction de HautParleur" << endl;
    }
};


class CasqueBT : public SortieAudio {
public:
    void ouvrir() override {
        cout << "Casque Bluetooth connecté" << endl;
    }

    void jouer(const string& son) override {
        cout << "Casque Bluetooth joue : " << son << endl;
    }

    void fermer() override {
        cout << "Casque Bluetooth déconnecté" << endl;
    }

    ~CasqueBT() override {
        cout << "Destruction de CasqueBT" << endl;
    }
};


class SortieHDMI : public SortieAudio {
public:
    void ouvrir() override {
        cout << "Sortie HDMI activée" << endl;
    }

    void jouer(const string& son) override {
        cout << "Sortie HDMI joue : " << son << endl;
    }

    void fermer() override {
        cout << "Sortie HDMI désactivée" << endl;
    }

    ~SortieHDMI() override {
        cout << "Destruction de SortieHDMI" << endl;
    }
};


void tester(SortieAudio* sortie) {
    sortie->ouvrir();
    sortie->jouer("Musique de test");
    sortie->fermer();
}


int main() {
    vector<SortieAudio*> peripheriques;

    
    peripheriques.push_back(new HautParleur());
    peripheriques.push_back(new CasqueBT());
    peripheriques.push_back(new SortieHDMI());

    
    for (SortieAudio* p : peripheriques) {
        cout << "---- Test périphérique ----" << endl;
        tester(p);
    }

    
    for (SortieAudio* p : peripheriques) {
        delete p; 
    }
    peripheriques.clear();

    return 0;
}
