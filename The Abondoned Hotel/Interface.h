#pragma once
#include <string>
#include <vector>
class Joueur;
class Interface
{
public:
    Interface();
    ~Interface();
    void actualiser(float deltaTime);
    void afficherMessage(std::string texte, float duree = 3.0f);
    void basculerInventaire();
    void dessinerInventaire(const Joueur& joueur) const;
    void dessinerMenu(bool partieCommencee) const;
    int choisirSallePartieB(const std::vector<int>& touches) const;
    void dessinerDiagnostic(const std::string& texte) const;
    void dessinerInformations(const Joueur& joueur, bool sourisCapturee, const std::string& interaction) const;
private:
    bool inventaireVisible = false;
    std::string message;
    float tempsMessage = 0.0f;
};

