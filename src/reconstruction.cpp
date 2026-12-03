#include <cmath>
#include "../include/reconstruction.h"

void incertitude_angulaire(const Plan& plan1, const Plan& plan2, const Muon& mu, double& sigma_theta, double& sigma_phi) {

    double sigma_y = (plan1.L / plan1.n) / sqrt(12.0); // sqrt(12) provient de l'énoncé
    double sigma_z = (plan1.l / plan1.m) / sqrt(12.0);

    double t1    = (plan1.x - mu.x0) / mu.dx;
    double y1    = mu.y0 + t1 * mu.dy;
    double z1    = mu.z0 + t1 * mu.dz;

    double t2    = (plan2.x - mu.x0) / mu.dx;
    double y2    = mu.y0 + t2 * mu.dy;
    double z2    = mu.z0 + t2 * mu.dz;

    double delta_x = plan2.x - plan1.x;
    double delta_y = y2 - y1;
    double delta_z = z2 - z1;
    double r       = sqrt(delta_y*delta_y + delta_z*delta_z);

    if (mu.theta < 0.05) 
    { 
        sigma_theta = 0;
        sigma_phi   = 0;
        return;
    }

    if (r == 0) { sigma_theta = 0; sigma_phi = 0; return; }

    double denom_theta = (delta_x*delta_x + r*r) * r;
    sigma_theta = (delta_x / denom_theta) * sqrt(2.0 * (delta_y*delta_y * sigma_y*sigma_y + delta_z*delta_z * sigma_z*sigma_z));

    sigma_phi = (sqrt(2.0) / (r*r)) * sqrt(delta_z*delta_z * sigma_y*sigma_y + delta_y*delta_y * sigma_z*sigma_z);
}

void reconstruire_angles(const Plan& plan1, const Plan& plan2, const Muon& mu, double& theta_reco, double& phi_reco) {

    double coy1, coz1, coy2, coz2;
    plan1.centre_segment(mu, coy1, coz1);
    plan2.centre_segment(mu, coy2, coz2);

    double delta_x = plan2.x - plan1.x;
    double delta_y = coy2 - coy1;
    double delta_z = coz2 - coz1;

    double norme = sqrt(delta_x*delta_x + delta_y*delta_y + delta_z*delta_z);

    // On reconstruit les angles avec les formules :
    theta_reco = acos(delta_x / norme);
    phi_reco   = atan2(delta_z, delta_y);

    if (phi_reco < 0) phi_reco += 2.0 * M_PI; // puisqu'il s'agit d'angle, donc par définition modulo 2pi 
}