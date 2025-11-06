#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <sstream>
using namespace std;


class Plugin {
public:
    virtual std::string nom() const = 0;
    virtual std::string traiter(const std::string& texte) = 0;
    virtual ~Plugin() = default;

    
    static unique_ptr<Plugin> creerPlugin(const std::string& type);
};


class CorrecteurOrthographique : public Plugin {
public:
    std::string nom() const override { return "CorrecteurOrthographique"; }

    std::string traiter(const std::string& texte) override {
        std::string t = texte;
        size_t pos = t.find("teh");
        while(pos != string::npos) {
            t.replace(pos, 3, "the");
            pos = t.find("teh", pos + 3);
        }
        return t;
    }
};


class TraducteurAnglais : public Plugin {
public:
    std::string nom() const override { return "TraducteurAnglais"; }

    std::string traiter(const std::string& texte) override {
        std::string t = texte;

        size_t pos = t.find("bonjour");
        while(pos != string::npos) {
            t.replace(pos, 7, "hello");
            pos = t.find("bonjour", pos + 5);
        }
        pos = t.find("monde");
        while(pos != string::npos) {
            t.replace(pos, 5, "world");
            pos = t.find("monde", pos + 5);
        }
        return t;
    }
};


class AnalyseurStyle : public Plugin {
public:
    std::string nom() const override { return "AnalyseurStyle"; }

    std::string traiter(const std::string& texte) override {
        std::istringstream iss(texte);
        std::string phrase;
        int longues = 0;
        while(getline(iss, phrase, '.')) {
            if (phrase.size() > 50) ++longues;
        }
        return texte + "\n[AnalyseurStyle : " + to_string(longues) + " phrases trop longues]";
    }
};


unique_ptr<Plugin> Plugin::creerPlugin(const string& type) {
    if (type == "correcteur") return make_unique<CorrecteurOrthographique>();
    if (type == "traducteur") return make_unique<TraducteurAnglais>();
    if (type == "style") return make_unique<AnalyseurStyle>();
    return nullptr;
}


int main() {
    string texte;
    cout << "Entrez un texte : ";
    getline(cin, texte);

    vector<unique_ptr<Plugin>> plugins;
    plugins.push_back(Plugin::creerPlugin("correcteur"));
    plugins.push_back(Plugin::creerPlugin("traducteur"));
    plugins.push_back(Plugin::creerPlugin("style"));

    for (auto& p : plugins) {
        texte = p->traiter(texte);
        cout << "--- Plugin appliqué : " << p->nom() << " ---\n";
        cout << texte << "\n\n";
    }

    return 0;
}
