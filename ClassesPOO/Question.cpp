#include "Question.h"
#include <iostream>

Question::Question()
    : enonce("Combien font 2 + 2 ?"), bonneReponse("4"), reussie(false)
{
}

Question::Question(const std::string& enonce, const std::string& bonneReponse)
    : enonce(enonce), bonneReponse(bonneReponse), reussie(false)
{
}

void Question::afficherQuestion() const
{
    // La saisie de la reponse sera geree par l'interface.
    std::cout << enonce << '\n';
}

bool Question::verifierReponse(const std::string& reponse)
{
    if (reponse == bonneReponse)
    {
        reussie = true;
        return true;
    }

    // Une erreur n'annule pas une reussite deja obtenue.
    return false;
}

bool Question::estReussie() const
{
    return reussie;
}

void Question::reinitialiser()
{
    // Conserve l'enonce et la bonne reponse pour une nouvelle partie.
    reussie = false;
}
