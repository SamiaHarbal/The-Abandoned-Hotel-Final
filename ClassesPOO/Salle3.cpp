#include "Salle3.h"
#include <iostream>

std::vector<Question> Salle3::creerQuestionsExemple()
{
    // Questions de demonstration. Le constructeur parametre accepte aussi
    // les futures questions de droit marocain, une fois leur contenu valide.
    return {
        Question("Combien de jours compte une semaine ? (chiffre)", "7"),
        Question("Combien de mois compte une annee ? (chiffres)", "12"),
        Question("Combien de cotes possede un carre ? (chiffre)", "4")
    };
}
Salle3::Salle3(bool bonusSalle1, bool bonusSalle2, int dureeSecondes)
    : Salle3(creerQuestionsExemple(), bonusSalle1, bonusSalle2, dureeSecondes)
{
}
Salle3::Salle3(const std::vector<Question>& questions, bool bonusSalle1,
               bool bonusSalle2, int dureeSecondes)
    : Salle(3, "Le defi final", dureeSecondes),
      questions(questions.empty() ? creerQuestionsExemple() : questions),
      bombe(static_cast<int>(this->questions.size())), commencee(false),
      carteRecuperee(false), bonusSalle1Disponible(bonusSalle1),
      bonusSalle2Disponible(bonusSalle2), bonusSalle1Utilise(false), bonusSalle2Utilise(false)
{
    // La salle possede ses propres copies, toutes non reussies au depart.
    for (Question& question : this->questions)
        question.reinitialiser();
}
void Salle3::demarrer()
{
    Salle::demarrer();
    commencee = true;
    bombe.commencerDefi();
    actualiserEtat();
}
void Salle3::afficherInformations() const
{
    Salle::afficherInformations();
    std::cout << "Bombe desamorcee : " << (bombeDesamorcee() ? "oui" : "non") << '\n';
    std::cout << "Defi perdu : " << (estPerdue() ? "oui" : "non") << '\n';
}
bool Salle3::afficherQuestion(int numero) const
{
    if (numero < 1 || numero > static_cast<int>(questions.size()))
        return false;
    questions[numero - 1].afficherQuestion();
    return true;
}
bool Salle3::repondreQuestion(int numero, const std::string& reponse)
{
    actualiserEtat();
    if (!commencee || estTerminee() || estPerdue()
        || numero < 1 || numero > static_cast<int>(questions.size()))
        return false;
    Question& question = questions[numero - 1];
    // Une question deja reussie ne doit jamais compter une seconde fois.
    if (question.estReussie())
        return false;
    if (!question.verifierReponse(reponse))
    {
        bombe.gererMauvaiseReponse();
        return false;
    }
    return bombe.enregistrerBonneReponse();
}
bool Salle3::bombeDesamorcee() const { return bombe.estDesamorcee(); }
bool Salle3::utiliserBonusSalle1()
{
    actualiserEtat();
    if (!commencee || estTerminee() || estPerdue() || !bonusSalle1Disponible || bonusSalle1Utilise)
        return false;
    bonusSalle1Utilise = true;
    return true;
}
bool Salle3::utiliserBonusSalle2()
{
    actualiserEtat();
    if (!commencee || estTerminee() || estPerdue() || !bonusSalle2Disponible || bonusSalle2Utilise)
        return false;
    bonusSalle2Utilise = true;
    return true;
}
std::string Salle3::getIndiceBonusSalle1() const
{
    // Indices generaux compatibles avec les questions personnalisees.
    return bonusSalle1Utilise ? "Respectez exactement le format demande : chiffres, espaces et majuscules." : "";
}
std::string Salle3::getIndiceBonusSalle2() const
{
    return bonusSalle2Utilise ? "Vous pouvez reessayer sans perdre vos bonnes reponses ; traitez d'abord les questions faciles." : "";
}
bool Salle3::recupererCarte()
{
    actualiserEtat();
    if (!commencee || estTerminee() || estPerdue() || carteRecuperee)
        return false;
    carteRecuperee = true;
    return true;
}
bool Salle3::peutTerminer() const
{
    return commencee && !estTerminee() && !estPerdue()
        && bombeDesamorcee() && carteRecuperee;
}
bool Salle3::sortir()
{
    actualiserEtat();
    if (!peutTerminer())
        return false;
    terminer();
    return true;
}
void Salle3::actualiserEtat()
{
    if (commencee && !estTerminee() && tempsEcoule())
        bombe.signalerTempsEcoule();
}
bool Salle3::estPerdue() const
{
    // Meme desamorcee, la bombe ne dispense pas de sortir a temps.
    return commencee && !estTerminee() && (tempsEcoule() || bombe.estPerdue());
}

int Salle3::getNombreQuestionsReussies() const {
    int total = 0;
    for (const Question& question : questions)
        if (question.estReussie()) ++total;
    return total;
}
