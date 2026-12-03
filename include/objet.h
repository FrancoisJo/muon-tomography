#ifndef OBJET_H
#define OBJET_H

#include "muon.h"

class Objet {
public:
    double cox, coy, coz; // position centre objet

    double taille;   // côté du cube

    const double D = 10;   // en m; j'ai pris 10 pour rendre plus flagrant l'absorption pour une courte distance

    // Méthodes
    double longueur_traversee(const Muon& mu) const;
    bool est_absorbe(const Muon& mu) const;
};

#endif