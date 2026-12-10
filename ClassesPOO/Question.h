#pragma once
#include <string>
using namespace std;
class Question
{
private:
    string enonce;
    string bonneReponse;
    bool reussie;

public:
    Question();
    Question(const string& enonce, const string& bonneReponse);

    void afficherQuestion() const;
    bool verifierReponse(const string& reponse);
    bool estReussie() const;
    void reinitialiser();
};


