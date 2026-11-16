#ifndef QUESTION_H
#define QUESTION_H

#include <string>

// Gere une question a reponse courte, independamment du puzzle.
class Question
{
private:
    std::string enonce;
    std::string bonneReponse;
    bool reussie;

public:
    Question();
    Question(const std::string& enonce, const std::string& bonneReponse);

    void afficherQuestion() const;
    // Compare exactement la reponse recue avec la reponse attendue.
    bool verifierReponse(const std::string& reponse);
    bool estReussie() const;
    void reinitialiser();
};

#endif
