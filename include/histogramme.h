#ifndef HISTOGRAMME_H
#define HISTOGRAMME_H

#include <string>

class Histogramme1D {
public:
    int n_bins;
    double val_min;
    double val_max;
    int* comptage;

    void initialiser(int n, double min, double max);
    void remplir(double val);
    void ecrire(const std::string& nom_fichier) const;
    void liberer();
};

class Histogramme2D {
public:
    int n_bins_theta;
    int n_bins_phi;
    double theta_max;
    double phi_max;
    int** comptage;

    void initialiser(int n_theta, int n_phi);
    void remplir(double theta, double phi);
    void ecrire(const std::string& nom_fichier) const;
    void liberer();
    void comparer(const Histogramme2D& autre, const std::string& nom_fichier) const;
};

#endif