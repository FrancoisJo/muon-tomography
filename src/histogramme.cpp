#include <fstream>
#include <cmath>
#include "../include/histogramme.h"

void Histogramme1D::initialiser(int n, double min, double max) {
    n_bins  = n;
    val_min = min;
    val_max = max;
    comptage = new int[n_bins];
    for (int i = 0; i < n_bins; i++) comptage[i] = 0;
}

void Histogramme1D::remplir(double val) {
    int i = (int)((val - val_min) / (val_max - val_min) * n_bins);
    if (i < 0 || i >= n_bins) return;
    comptage[i]++;
}

void Histogramme1D::ecrire(const std::string& nom_fichier) const {
    std::ofstream f(nom_fichier);
    f << "# centre   comptage\n";
    double d = (val_max - val_min) / n_bins;
    for (int i = 0; i < n_bins; i++) {
        double centre = val_min + (i + 0.5) * d;
        f << centre << "   " << comptage[i] << "\n";
    }
}

void Histogramme1D::liberer() {
    delete[] comptage;
}

void Histogramme2D::initialiser(int n_theta, int n_phi) {
    n_bins_theta = n_theta;
    n_bins_phi   = n_phi;
    theta_max    = M_PI / 2.0;
    phi_max      = M_PI * 2;

    comptage = new int*[n_bins_theta];
    for (int i = 0; i < n_bins_theta; i++) {
        comptage[i] = new int[n_bins_phi];
        for (int j = 0; j < n_bins_phi; j++) {
            comptage[i][j] = 0;
        }
    }
}

void Histogramme2D::remplir(double theta, double phi) {
    int i = (int)(theta / theta_max * n_bins_theta);
    int j = (int)(phi   / phi_max   * n_bins_phi);
    if (i < 0 || i >= n_bins_theta) return;
    if (j < 0 || j >= n_bins_phi)   return;
    comptage[i][j]++;
}

void Histogramme2D::ecrire(const std::string& nom_fichier) const {
    std::ofstream f(nom_fichier);
    f << "# theta_centre   phi_centre   comptage\n";
    double d_theta = theta_max / n_bins_theta;
    double d_phi   = phi_max   / n_bins_phi;
    for (int i = 0; i < n_bins_theta; i++) {
        for (int j = 0; j < n_bins_phi; j++) {
            double theta_centre = (i + 0.5) * d_theta;
            double phi_centre   = (j + 0.5) * d_phi;
            f << theta_centre << "   " << phi_centre << "   " << comptage[i][j] << "\n";
        }
    }
}

void Histogramme2D::liberer() {
    for (int i = 0; i < n_bins_theta; i++) delete[] comptage[i];
    delete[] comptage;
}

void Histogramme2D::comparer(const Histogramme2D& autre, const std::string& nom_fichier) const {

    std::ofstream f(nom_fichier);
    f << "# theta_centre   phi_centre   significance\n";

    double d_theta = theta_max / n_bins_theta;
    double d_phi   = phi_max   / n_bins_phi;

    for (int i = 0; i < n_bins_theta; i++) {
        for (int j = 0; j < n_bins_phi; j++) {
            double theta_centre = (i + 0.5) * d_theta;
            double phi_centre   = (j + 0.5) * d_phi;

            int N_ref = comptage[i][j];
            int N_obj = autre.comptage[i][j];

            // Significance : (N_ref - N_obj) / sqrt(N_ref) provient de l'énoncé
            double significance = 0;
            if (N_ref > 0)
                significance = (N_ref - N_obj) / sqrt((double)N_ref);

            f << theta_centre << "   " << phi_centre << "   " << significance << "\n";
        }
    }
}