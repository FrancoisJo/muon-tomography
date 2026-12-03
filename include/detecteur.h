#ifndef DETECTEUR_H
#define DETECTEUR_H

#include "muon.h"

class Plan {
public :
    double x;               // position sur l'axe x
    double L = 1 ;          // longueur le long de l'axe y; en m
    double l = 1 ;          // longueur le long de l'axe z; en m
    int n = 10;             // nombre de segments en y
    int m = 10;             // nombre de segments en z

    bool est_touche(const Muon& mu) const;
    void centre_segment(const Muon& mu, double& coy, double& coz) const;
};

#endif