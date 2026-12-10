#pragma once
#include <string>
#include <vector>
using namespace std;
class Joueur;
class Interface
{
public:
    Interface();
    ~Interface();
    void actualiser(float deltaTime);
    void afficherMessage(string texte, float duree = 3.0f);
    void basculerInventaire();
    void dessinerInventaire(const Joueur& joueur) const;
    void dessinerMenu(bool partieCommencee) const;
    int choisirSallePartieB(const vector<int>& touches) const;
    void dessinerDiagnostic(const string& texte) const;
    void dessinerInformations(const Joueur& joueur, bool sourisCapturee, const string& interaction) const;
private:
    bool inventaireVisible = false;
    string message;
    float tempsMessage = 0.0f;
};

