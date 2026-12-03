#include <cmath>
#include "../include/detecteur.h"

bool Plan::est_touche(const Muon& mu) const {

    if (mu.dx == 0) return false; // Vérifie le cas ou le plan n'est jamais touché 

    // Calcul du paramètre t au point d'impact
    double t = (x - mu.x0) / mu.dx;

    // t doit être positif
    if (t < 0) return false;

    // Coordonnées du point d'impact
    double z_impact = mu.z0 + t * mu.dz;
    double y_impact = mu.y0 + t * mu.dy;

    // Le point est-il dans les dimensions du plan ?
    if (z_impact < -l/2.0 || z_impact > l/2.0) return false;
    if (y_impact < -L/2.0 || y_impact > L/2.0) return false;

    return true;
}

void Plan::centre_segment(const Muon& mu, double& coy, double& coz) const {

    double dz = l / m;
    double dy = L / n;

    // Puisqu'il est touché on calcul le point d'impact
    double t = (x - mu.x0) / mu.dx;
    double y_impact = mu.y0 + t * mu.dy;
    double z_impact = mu.z0 + t * mu.dz;

    // savoir quel segment touché
    int iy = (int)((y_impact - (-L/2.0)) / dy);
    int iz = (int)((z_impact - (-l/2.0)) / dz);

    // Coord du centre du segment
    coy = -L/2.0 + (iy + 0.5) * dy;
    coz = -l/2.0 + (iz + 0.5) * dz;
}