#include "Salle2.h"
#include <algorithm>
#include <iostream>

Salle2::Salle2(bool bonusSalle1, int dureeSecondes)
    : Salle(2, "La salle des enigmes", dureeSecondes), commencee(false),
      bonusSalle1Disponible(bonusSalle1), bonusSalle1Utilise(false),
      cleRecuperee(false), deuxiemeBonusObtenu(false)
{
    // Exemples simples a remplacer par les enigmes definitives.
    enigmes.push_back(Question("Combien de cotes possede un triangle ? (chiffre)", "3"));
    enigmes.push_back(Question("Completez : 2, 4, 6, ... (chiffre)", "8"));
}
void Salle2::demarrer()
{
    Salle::demarrer();
    commencee = true;
}
void Salle2::afficherInformations() const
{
    Salle::afficherInformations();
    std::cout << "Objets trouves : " << objetsTrouves.size() << " / 2\n";
    for (const Question& enigme : enigmes)
        enigme.afficherQuestion();
}
bool Salle2::afficherEnigme(int numero) const
{
    if (numero < 1 || numero > static_cast<int>(enigmes.size()))
        return false;
    enigmes[numero - 1].afficherQuestion();
    return true;
}
bool Salle2::repondreEnigme(int numero, const std::string& reponse)
{
    if (!commencee || estTerminee() || numero < 1 || numero > static_cast<int>(enigmes.size()))
        return false;
    Question& enigme = enigmes[numero - 1];
    if (enigme.estReussie())
        return false;
    return enigme.verifierReponse(reponse);
}
bool Salle2::ramasserObjet(int identifiant)
{
    if (!commencee || estTerminee() || identifiant < 1 || identifiant > 2
        || std::find(objetsTrouves.begin(), objetsTrouves.end(), identifiant) != objetsTrouves.end())
        return false;
    objetsTrouves.push_back(identifiant);
    return true;
}
bool Salle2::utiliserBonus()
{
    if (!commencee || estTerminee() || !bonusSalle1Restant())
        return false;
    bonusSalle1Utilise = true;
    return true;
}
std::string Salle2::getIndiceBonus() const
{
    return bonusSalle1Utilise ? "La suite augmente de deux a chaque nombre." : "";
}
bool Salle2::bonusSalle1Restant() const
{
    return bonusSalle1Disponible && !bonusSalle1Utilise;
}
bool Salle2::cleDisponible() const
{
    if (!commencee || cleRecuperee || objetsTrouves.size() != 2)
        return false;
    for (const Question& enigme : enigmes)
        if (!enigme.estReussie())
            return false;
    return true;
}
bool Salle2::recupererCle()
{
    if (estTerminee() || !cleDisponible())
        return false;
    cleRecuperee = true;
    // Comme en Salle1, on peut continuer apres expiration, sans bonus.
    deuxiemeBonusObtenu = !tempsEcoule();
    terminer();
    return true;
}
bool Salle2::deuxiemeBonusDisponible() const { return deuxiemeBonusObtenu; }
bool Salle2::peutTerminer() const {
    return coffreFacultatif ? enigmesResolues() : cleRecuperee;
}

Salle2::Salle2(const std::vector<Question>& questions, bool bonusSalle1, int dureeSecondes)
    : Salle2(bonusSalle1, dureeSecondes) {
    enigmes = questions;
    for (Question& question : enigmes) question.reinitialiser();
    coffreFacultatif = true;
}
bool Salle2::enigmesResolues() const {
    if (enigmes.empty()) return false;
    for (const Question& question : enigmes)
        if (!question.estReussie()) return false;
    return true;
}
bool Salle2::sortir() {
    if (!commencee || estTerminee() || !peutTerminer()) return false;
    deuxiemeBonusObtenu = !tempsEcoule();
    terminer();
    return true;
}
