#ifndef MUON_H
#define MUON_H

const double z_max = 2, y_max = 2 , x_source = 0; // On limite la taille du plan dans lequel sera généré les muons

class Muon {
public :
    double theta;   //zénital
    double phi;     //Azimutal
    double poids;
    double x0, y0, z0;
    double dx, dy, dz;

    void generer();
    void calculer_direction();
};

#endif