#include <cmath>
#include <random>
#include <algorithm> 
#include "../include/objet.h"

double aleatoire(); 

double Objet::longueur_traversee(const Muon& mu) const {

    // On calcul la longueur traversé à partir du point d'entré et de sortie
    double demi = taille / 2.0;
    
    // x;  cox : centre objet suivant x 
    double tx_min = (cox - demi - mu.x0) / mu.dx;
    double tx_max = (cox + demi - mu.x0) / mu.dx;
    if (tx_min > tx_max) std::swap(tx_min, tx_max); // sécurité inversant tmin et tmax en cas d'erreur de calcul provenant des signes

    // y
    double ty_min = (coy - demi - mu.y0) / mu.dy;
    double ty_max = (coy + demi - mu.y0) / mu.dy;
    if (ty_min > ty_max) std::swap(ty_min, ty_max);

    // z
    double tz_min = (coz - demi - mu.z0) / mu.dz;
    double tz_max = (coz + demi - mu.z0) / mu.dz;
    if (tz_min > tz_max) std::swap(tz_min, tz_max);

    // Un point est dans l'objet si ces trois composantes sont dans l'objet
    double t_entree = std::max({tx_min, ty_min, tz_min});
    double t_sortie = std::min({tx_max, ty_max, tz_max});

    // Si t_sortie < t_entree : le muon ne traverse pas le cube
    if (t_sortie < t_entree) return 0.0;

    // La longueur traversée sur chaque composante
    double lx = (t_sortie - t_entree) * mu.dx;
    double ly = (t_sortie - t_entree) * mu.dy;
    double lz = (t_sortie - t_entree) * mu.dz;

    return sqrt(lx*lx + ly*ly + lz*lz); // Calcul de cette norme 
}

bool Objet::est_absorbe(const Muon& mu) const {

    double d = longueur_traversee(mu);

    // Si le muon ne traverse pas l'objet il n'est pas absorbé
    if (d == 0.0) return false;

    // Probabilité de survie, Formule issu de l'énoncé 
    double proba_survie = exp(-d / D); // d est numériquement calculé en haut, et D = 4m

    return aleatoire() > proba_survie;  // absorbé si u > e^{-d/D}
}