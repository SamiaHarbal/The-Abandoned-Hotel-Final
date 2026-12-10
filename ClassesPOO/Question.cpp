#include "Question.h"
#include <iostream>

Question::Question()
    : enonce("Combien font 2 + 2 ?"), bonneReponse("4"), reussie(false)
{
}

Question::Question(const string& enonce, const string& bonneReponse)
    : enonce(enonce), bonneReponse(bonneReponse), reussie(false)
{
}

void Question::afficherQuestion() const
{
    cout << enonce << '\n';
}

bool Question::verifierReponse(const string& reponse)
{
    if (reponse == bonneReponse)
    {
        reussie = true;
        return true;
    }

    return false;
}

bool Question::estReussie() const
{
    return reussie;
}

void Question::reinitialiser()
{
    reussie = false;
}
