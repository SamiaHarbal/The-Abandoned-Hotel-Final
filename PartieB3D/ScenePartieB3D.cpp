#include "ScenePartieB3D.h"

#include <algorithm>
#include <cmath>

namespace hotel3d {

void dessinerChambre13Decor();
void dessinerSousSolDecor();

namespace {
Vector3 V(float x, float y, float z) { return Vector3{x, y, z}; }
Color C(unsigned char r, unsigned char g, unsigned char b, unsigned char a = 255) {
    return Color{r, g, b, a};
}
float distanceXZ(Vector3 a, Vector3 b) {
    const float x = a.x - b.x;
    const float z = a.z - b.z;
    return std::sqrt(x*x + z*z);
}
const char* nomSalle(SalleId salle) {
    switch (salle) {
    case SalleId::Reception: return "SALLE 1  /  RECEPTION";
    case SalleId::Chambre13: return "SALLE 2  /  CHAMBRE 13";
    default: return "SALLE 3  /  SOUS-SOL";
    }
}
void meuble(Vector3 p, Vector3 taille, Color couleur) {
    DrawCubeV(p, taille, couleur);
    DrawCubeWiresV(p, taille, C(21, 24, 27));
}
} // namespace

ScenePartieB3D::ScenePartieB3D() { entrerDansSalle(SalleId::Reception); }

void ScenePartieB3D::entrerDansSalle(SalleId salle) {
    salleAffichee_ = salle;
    orientation_ = 0.0f;
    inclinaison_ = -0.02f;
    camera_.position = V(0.0f, 1.65f, 5.5f);
    camera_.target = V(0.0f, 1.62f, 4.5f);
    camera_.up = V(0.0f, 1.0f, 0.0f);
    camera_.fovy = 70.0f;
    camera_.projection = CAMERA_PERSPECTIVE;
    prochaineAction_ = {};
    cibleValide_ = false;
    nomCible_.clear();
    if (!sourisCapturee_ && IsWindowReady()) {
        DisableCursor();
        sourisCapturee_ = true;
    }
}

void ScenePartieB3D::libererSouris() {
    if (sourisCapturee_) { EnableCursor(); sourisCapturee_ = false; }
}

void ScenePartieB3D::bloquerInteractions(bool bloquer) {
    interactionBloquee_ = bloquer;
    if (bloquer) libererSouris();
}

void ScenePartieB3D::deplacerCamera(float dt) {
    if (IsKeyPressed(KEY_TAB)) {
        if (sourisCapturee_) libererSouris();
        else { DisableCursor(); sourisCapturee_ = true; }
    }
    if (!sourisCapturee_ && IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
        DisableCursor(); sourisCapturee_ = true;
    }
    if (sourisCapturee_) {
        Vector2 mouvement = GetMouseDelta();
        orientation_ += mouvement.x * 0.0024f;
        inclinaison_ -= mouvement.y * 0.0024f;
        inclinaison_ = std::clamp(inclinaison_, -1.35f, 1.35f);
    }
    if (sourisCapturee_) {
        float avance = 0.0f, cote = 0.0f;
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)) avance += 1.0f;
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)) avance -= 1.0f;
        if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT)) cote += 1.0f;
        if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT)) cote -= 1.0f;
        const float longueur = std::sqrt(avance*avance + cote*cote);
        if (longueur > 0.0f) { avance /= longueur; cote /= longueur; }
        const float vitesse = IsKeyDown(KEY_LEFT_SHIFT) ? 5.0f : 3.2f;
        camera_.position.x += (std::sin(orientation_)*avance + std::cos(orientation_)*cote)*vitesse*dt;
        camera_.position.z += (-std::cos(orientation_)*avance + std::sin(orientation_)*cote)*vitesse*dt;
        // Limite simple aux murs de la salle. Pas de moteur de collision externe.
        camera_.position.x = std::clamp(camera_.position.x, -6.25f, 6.25f);
        camera_.position.z = std::clamp(camera_.position.z, -7.1f, 7.1f);
    }
    camera_.target = V(camera_.position.x + std::sin(orientation_)*std::cos(inclinaison_),
                       camera_.position.y + std::sin(inclinaison_),
                       camera_.position.z - std::cos(orientation_)*std::cos(inclinaison_));
}

void ScenePartieB3D::ajouterObjets(const EtatAffichage& etat,
                                   std::array<Objet3D, 10>& objets, int& taille) const {
    auto ajouter = [&](TypeAction type, int indice, Vector3 p, const char* nom, Color col) {
        if (taille < static_cast<int>(objets.size())) objets[taille++] = Objet3D{type, indice, p, nom, col};
    };
    taille = 0;
    const Color orPale = C(228, 192, 93);
    const Color cyan = C(85, 200, 224);
    if (etat.salle == SalleId::Reception) {
        const Vector3 positions[5] = {V(-4.7f, 1.12f, 1.9f), V(4.7f, 1.10f, 1.5f),
            V(-4.5f, 1.20f, -3.6f), V(4.5f, 1.18f, -4.8f), V(0.0f, 1.18f, -2.8f)};
        for (int i = 0; i < 5; ++i) {
            if (!etat.piecesRecuperees[static_cast<size_t>(i)])
                ajouter(TypeAction::RamasserPiece, i, positions[i], "Piece de puzzle", orPale);
        }
        ajouter(TypeAction::DemanderIndice, -1, V(5.1f, 1.3f, 4.45f), "Question / indice", cyan);
        if (etat.cleVisible && !etat.cleRecuperee)
            ajouter(TypeAction::RamasserCle, -1, V(0.0f, 1.15f, -4.5f), "Cle de la chambre", orPale);
    } else if (etat.salle == SalleId::Chambre13) {
        if (!etat.coffreOuvert)
            ajouter(TypeAction::FouillerCoffre, -1, V(-4.5f, 1.05f, -2.8f), "Coffre ancien", orPale);
        if (!etat.enigmeSalle2Resolue)
            ajouter(TypeAction::ResoudreEnigme, -1, V(4.1f, 1.3f, -3.8f), "Enigme de la chambre", cyan);
    } else {
        if (!etat.bombeDesamorcee)
            ajouter(TypeAction::QuestionBombe, -1, V(-3.3f, 1.25f, -3.8f), "Bombe fictive / questions", C(219, 84, 83));
        if (!etat.carteRecuperee)
            ajouter(TypeAction::RecupererCarte, -1, V(4.35f, 1.15f, -4.7f), "Sac / carte d'acces", orPale);
    }
    ajouter(TypeAction::OuvrirPorte, -1, V(0.0f, 1.0f, -7.65f), "Porte de sortie", C(162, 128, 94));
}

void ScenePartieB3D::choisirCible(const EtatAffichage& etat, const Camera3D& camera) {
    const float vx = camera.target.x - camera.position.x;
    const float vz = camera.target.z - camera.position.z;
    const float longueur = std::hypot(vx, vz);
    std::array<Objet3D, 10> objets{};
    int taille = 0;
    ajouterObjets(etat, objets, taille);
    cibleValide_ = false;
    prochaineAction_ = {};
    if (longueur < 0.001f) return;
    float meilleurScore = -1.0f;
    for (int i = 0; i < taille; ++i) {
        const Objet3D& objet = objets[i];
        const float distance = distanceXZ(camera.position, objet.position);
        if (distance > 2.55f || distance < 0.001f) continue;
        const float dx = (objet.position.x - camera.position.x)/distance;
        const float dz = (objet.position.z - camera.position.z)/distance;
        const float versObjet = (dx*vx + dz*vz) / longueur;
        if (versObjet < 0.35f) continue;
        const float score = versObjet - distance*0.08f;
        if (score > meilleurScore) {
            meilleurScore = score;
            cibleValide_ = true;
            positionCible_ = objet.position;
            nomCible_ = objet.nom;
            prochaineAction_ = {objet.action, objet.indice};
        }
    }
    if (!cibleValide_) prochaineAction_ = {};
}

void ScenePartieB3D::actualiser(float dt, const EtatAffichage& etat) {
    if (etat.salle != salleAffichee_) entrerDansSalle(etat.salle);
    if (!interactionBloquee_ && !etat.victoire && !etat.defaite)
        deplacerCamera(std::clamp(dt, 0.0f, 0.08f));
    actualiser(etat, camera_, IsKeyPressed(KEY_E) && sourisCapturee_);
}

void ScenePartieB3D::actualiser(const EtatAffichage& etat, const Camera3D& camera, bool interagir) {
    if (etat.salle == SalleId::Reception) reception_.load();
    if (interactionBloquee_ || etat.victoire || etat.defaite) {
        cibleValide_ = false;
        prochaineAction_ = {};
        return;
    }
    choisirCible(etat, camera);
    if (!interagir) prochaineAction_ = {};
}

Action3D ScenePartieB3D::prendreAction() {
    Action3D resultat = prochaineAction_;
    prochaineAction_ = {};
    return resultat;
}

void ScenePartieB3D::dessinerPiece(const EtatAffichage& etat, const Camera3D& camera) const {
    if (etat.salle == SalleId::Reception) { reception_.draw(camera.position); return; }
    if (etat.salle == SalleId::Chambre13) { dessinerChambre13Decor(); return; }
    if (etat.salle == SalleId::SousSol) { dessinerSousSolDecor(); return; }
    Color mur = C(63, 70, 77);
    Color sol = C(73, 57, 48);
    if (etat.salle == SalleId::Chambre13) { mur = C(65, 57, 73); sol = C(63, 52, 49); }
    if (etat.salle == SalleId::SousSol) { mur = C(48, 62, 66); sol = C(48, 54, 55); }
    meuble(V(0, 0.05f, 0), V(14.0f, 0.12f, 16.0f), sol);
    meuble(V(0, 3.4f, 0), V(14.0f, 0.18f, 16.0f), C(34, 39, 44));
    meuble(V(-7.05f, 1.7f, 0), V(0.15f, 3.4f, 16.0f), mur);
    meuble(V(7.05f, 1.7f, 0), V(0.15f, 3.4f, 16.0f), mur);
    meuble(V(0, 1.7f, 8.05f), V(14.0f, 3.4f, 0.15f), mur);
    meuble(V(0, 1.7f, -8.05f), V(14.0f, 3.4f, 0.15f), mur);
    for (int i = -7; i <= 7; ++i)
        DrawLine3D(V(-6.9f, 0.12f, static_cast<float>(i)), V(6.9f, 0.12f, static_cast<float>(i)), C(30, 29, 29));
    for (int i = -6; i <= 6; i += 2)
        meuble(V(static_cast<float>(i), 0.3f, -7.97f), V(0.07f, 0.6f, 0.07f), C(37, 37, 40));
    // Porte decorative. La transition n'est acceptee que par la logique du Jeu.
    meuble(V(0.0f, 1.35f, -7.87f), V(1.9f, 2.65f, 0.13f), C(92, 60, 49));
    meuble(V(-0.98f, 1.35f, -7.72f), V(0.13f, 2.84f, 0.18f), C(37, 30, 27));
    meuble(V(0.98f, 1.35f, -7.72f), V(0.13f, 2.84f, 0.18f), C(37, 30, 27));
    DrawSphere(V(0.68f, 1.3f, -7.72f), 0.08f, C(217, 183, 92));
    // Lampe au plafond et petits tuyaux.
    DrawCylinder(V(0, 3.05f, 0), 0.55f, 0.36f, 0.23f, 10, C(188, 150, 78));
    DrawSphere(V(0, 2.87f, 0), 0.24f, C(232, 191, 109));
    for (int i = -1; i <= 1; i += 2)
        meuble(V(static_cast<float>(i)*6.8f, 2.65f, 0), V(0.12f, 0.08f, 15.8f), C(95, 90, 77));
    // Decorations par salle : aucun modele externe necessaire.
    if (etat.salle == SalleId::Reception) {
        meuble(V(-2.0f, 0.65f, -1.05f), V(5.0f, 1.28f, 1.3f), C(94, 68, 56));
        meuble(V(-2.0f, 1.34f, -1.05f), V(5.3f, 0.14f, 1.55f), C(129, 99, 71));
        meuble(V(-5.2f, 0.65f, 2.0f), V(1.8f, 1.2f, 1.4f), C(105, 68, 55));
        meuble(V(5.0f, 0.65f, 1.55f), V(1.7f, 1.2f, 1.1f), C(102, 68, 55));
        meuble(V(-4.5f, 0.65f, -3.6f), V(1.3f, 1.1f, 1.1f), C(104, 68, 54));
        meuble(V(4.5f, 0.65f, -4.8f), V(1.3f, 1.1f, 1.1f), C(93, 63, 51));
        meuble(V(0.0f, 0.68f, -2.8f), V(1.5f, 1.0f, 1.25f), C(95, 68, 60));
        meuble(V(5.1f, 0.65f, 4.45f), V(1.4f, 1.15f, 1.15f), C(61, 86, 89));
    } else if (etat.salle == SalleId::Chambre13) {
        meuble(V(-3.6f, 0.32f, 2.0f), V(3.5f, 0.5f, 5.0f), C(91, 65, 55)); // lit
        meuble(V(-3.6f, 0.62f, 2.0f), V(3.1f, 0.18f, 4.6f), C(103, 102, 105));
        meuble(V(4.5f, 0.84f, -3.8f), V(2.0f, 1.65f, 1.35f), C(83, 62, 75));
        meuble(V(-4.5f, 0.65f, -2.8f), V(1.8f, 1.15f, 1.2f), C(109, 79, 53));
        meuble(V(5.6f, 1.65f, 2.5f), V(1.9f, 3.25f, 1.5f), C(71, 54, 46));
    } else {
        meuble(V(-3.3f, 0.7f, -3.8f), V(2.15f, 1.4f, 1.3f), C(70, 74, 82));
        meuble(V(4.35f, 0.6f, -4.7f), V(1.5f, 1.1f, 1.2f), C(71, 76, 78));
        meuble(V(-5.7f, 1.7f, 2.2f), V(1.3f, 3.3f, 1.8f), C(69, 74, 73));
        meuble(V(5.6f, 1.7f, 2.0f), V(1.25f, 3.3f, 1.8f), C(69, 74, 73));
    }
}

void ScenePartieB3D::dessinerObjets(const EtatAffichage& etat) const {
    std::array<Objet3D, 10> objets{};
    int taille = 0;
    ajouterObjets(etat, objets, taille);
    for (int i = 0; i < taille; ++i) {
        const Objet3D& o = objets[i];
        if (o.action == TypeAction::OuvrirPorte) continue;
        if (etat.salle == SalleId::Reception) {
            int kind = o.action == TypeAction::RamasserPiece ? 0 : (o.action == TypeAction::RamasserCle ? 1 : 2);
            reception_.drawObject(o.position, kind, cibleValide_ && distanceXZ(o.position, positionCible_) < 0.05f);
            continue;
        }
        if (etat.salle == SalleId::Chambre13) {
            if (o.action == TypeAction::ResoudreEnigme) {
                DrawCube(o.position, 0.55f, 0.035f, 0.42f, C(185, 172, 126));
                for (int line = 0; line < 5; ++line)
                    DrawCube(V(o.position.x, o.position.y + 0.02f, o.position.z - 0.14f + line*0.065f), 0.38f, 0.005f, 0.012f, C(70, 63, 48));
            }
            if (cibleValide_ && distanceXZ(o.position, positionCible_) < 0.05f)
                DrawCubeWires(o.position, 0.92f, 1.0f, 0.92f, C(240, 222, 141));
            continue;
        }
        if (o.action == TypeAction::RamasserPiece || o.action == TypeAction::RamasserCle ||
            o.action == TypeAction::RecupererCarte) {
            DrawCube(o.position, 0.48f, 0.23f, 0.48f, o.couleur);
            DrawCubeWires(o.position, 0.5f, 0.25f, 0.5f, C(18, 23, 26));
        } else if (o.action == TypeAction::QuestionBombe) {
            // Prop purement fictif pour la salle 3, pas un objet technique reel.
            meuble(o.position, V(0.86f, 0.8f, 0.58f), C(116, 38, 42));
            DrawCube(V(o.position.x, o.position.y + 0.1f, o.position.z + 0.32f),
                     0.48f, 0.18f, 0.05f, C(222, 85, 75));
        } else {
            DrawCube(o.position, 0.68f, 0.65f, 0.36f, o.couleur);
            DrawCubeWires(o.position, 0.69f, 0.66f, 0.37f, C(20, 22, 23));
        }
        if (cibleValide_ && distanceXZ(o.position, positionCible_) < 0.05f)
            DrawCubeWires(o.position, 0.92f, 1.0f, 0.92f, C(240, 222, 141));
    }
}

void ScenePartieB3D::dessinerInterface(const EtatAffichage& etat) const {
    const int largeur = GetScreenWidth(), hauteur = GetScreenHeight();
    DrawRectangle(0, 0, largeur, 100, Fade(C(10, 15, 21), 0.86f));
    DrawText("THE ABANDONED HOTEL", 24, 16, 25, C(237, 204, 149));
    DrawText(nomSalle(etat.salle), 26, 50, 18, RAYWHITE);
    DrawText(TextFormat("TEMPS  %02d:%02d", etat.secondesRestantes/60,
                        etat.secondesRestantes%60), largeur - 220, 24, 24,
             etat.secondesRestantes <= 20 ? C(243, 96, 83) : C(195, 232, 230));
    DrawRectangle(0, hauteur-95, largeur, 95, Fade(C(12, 17, 23), 0.88f));
    DrawText("WASD: bouger  |  Souris: regarder  |  E: interagir  |  TAB: souris  |  SHIFT: courir",
             20, hauteur-33, 15, LIGHTGRAY);
    if (etat.salle == SalleId::Reception) {
        DrawText(TextFormat("PUZZLE: %d/5  |  CLE: %s  |  BONUS: %s",
                            etat.piecesTrouvees, etat.cleRecuperee ? "OUI" : "NON",
                            etat.bonusSalle1 ? "OUI" : "NON"), 22, hauteur-77, 20, RAYWHITE);
    } else if (etat.salle == SalleId::Chambre13) {
        DrawText(TextFormat("COFFRE: %s  |  ENIGME: %s  |  BONUS: %s",
                            etat.coffreOuvert ? "OUVERT" : "FERME",
                            etat.enigmeSalle2Resolue ? "RESOLUE" : "A FAIRE",
                            etat.bonusSalle2 ? "OUI" : "NON"), 22, hauteur-77, 19, RAYWHITE);
    } else {
        DrawText(TextFormat("QUESTIONS: %d/%d  |  BOMBE: %s  |  CARTE: %s",
                            etat.questionsReussies, etat.nombreQuestions,
                            etat.bombeDesamorcee ? "DESARMEE" : "ACTIVE",
                            etat.carteRecuperee ? "OUI" : "NON"), 22, hauteur-77, 19, RAYWHITE);
    }
    // Mire de la camera.
    DrawLine(largeur/2-8, hauteur/2, largeur/2+8, hauteur/2, C(233, 218, 171));
    DrawLine(largeur/2, hauteur/2-8, largeur/2, hauteur/2+8, C(233, 218, 171));
    if (cibleValide_ && !interactionBloquee_ && !etat.victoire && !etat.defaite) {
        const int w = std::min(largeur-40, 520);
        DrawRectangle((largeur-w)/2, hauteur/2+36, w, 40, Fade(BLACK, 0.82f));
        DrawText(TextFormat("[E] %s", nomCible_.c_str()), (largeur-w)/2+16,
                 hauteur/2+46, 18, C(249, 226, 164));
    }
    DrawText(etat.message.c_str(), 23, 107, 17, C(247, 221, 163));
}

void ScenePartieB3D::dessiner(const EtatAffichage& etat) const {
    dessiner(etat, camera_);
}

void ScenePartieB3D::dessiner(const EtatAffichage& etat, const Camera3D& camera) const {
    ClearBackground(C(16, 21, 28));
    BeginMode3D(camera);
    dessinerPiece(etat, camera);
    dessinerObjets(etat);
    EndMode3D();
    dessinerInterface(etat);
}

void ScenePartieB3D::libererRessources() { reception_.release(); }

} // namespace hotel3d
