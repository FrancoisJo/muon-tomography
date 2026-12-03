#include <iostream>
#include <random>
#include <cmath>
#include "../include/muon.h"

double aleatoire() { // méthode vu en cours
    static std::random_device rd;
    static std::mt19937 gen(rd());
    static std::uniform_real_distribution<double> dist(0.0, 1.0);
    return dist(gen);
}

void Muon::generer() {
    phi   = 2 * M_PI * aleatoire();           // entre 0 et π
    theta = (M_PI / 2.0) * aleatoire();   // entre 0 et π/2
    z0 = z_max * (2.0 * aleatoire() - 1.0);
    y0 = y_max * (2.0 * aleatoire() - 1.0);
    x0 = x_source;
    calculer_direction();
}

void Muon::calculer_direction() {
    dx = cos(theta); // passage de sphérique à cartésien
    dy = sin(theta) * cos(phi);
    dz = sin(theta) * sin(phi);
}
