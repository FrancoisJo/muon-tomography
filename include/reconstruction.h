#ifndef RECONSTRUCTION_H
#define RECONSTRUCTION_H

#include "detecteur.h"
#include "muon.h"

void incertitude_angulaire(const Plan& plan1, const Plan& plan2,
                           const Muon& mu,
                           double& sigma_theta, double& sigma_phi);

void reconstruire_angles(const Plan& plan1, const Plan& plan2,
                         const Muon& mu,
                         double& theta_reco, double& phi_reco);

#endif