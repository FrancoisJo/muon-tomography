#include <iostream>
#include <fstream>
#include <cmath>
#include "../include/muon.h"
#include "../include/detecteur.h"
#include "../include/objet.h"
#include "../include/histogramme.h"
#include "../include/reconstruction.h"

// Retourne la significance globale pour un temps et une taille donnés
double simuler(double t_acqui, double taille_cube) {

    const double I0       = 0.8; // Enoncé : cm^-2 s^-1
    const double S_source = (2*200.0) * (2*200.0);
    const int    N_MUONS  = (int)(I0 * S_source * t_acqui);

    Plan plan1, plan2;
    plan1.x = 5;  //  position du plan sur l'axe x 
    plan1.L = 3;   // en m, on prend 2 pour le cas ou lon augmentera la taille de l'objet 
    plan1.l = 3;   
    plan1.n = 30; // m et n sont la ségmentation sans unités
    plan1.m = 30; 

    plan2.x = 7;   
    plan2.L = 3;   
    plan2.l = 3;   
    plan2.n = 30;   
    plan2.m = 30; 

    Objet cube; // on initialise les spécificités de l'objet
    cube.cox = 3;   cube.coy = 0;   cube.coz = 0;
    cube.taille = taille_cube;

    int n_ref = 0, n_obj = 0; // compteur initialiser, ref -> on touche le plan obj -> on touche plan + objet

    for (int i = 0; i < N_MUONS; i++) {
        Muon mu;
        mu.generer();
        if (!plan1.est_touche(mu)) continue;
        if (!plan2.est_touche(mu)) continue;

        // +1 à ref si touche plan
        n_ref++;

        // +1 a n_obj si plan + obj touché
        if (!cube.est_absorbe(mu)) n_obj++;
    }

    if (n_ref == 0) return 0;
    return (n_ref - n_obj) / sqrt((double)n_ref);  // retourne la signifiance
}

int main() {

    // --- Simulation principale (t=100s, taille=0.5m) ---
    //initialisation casi identique que celle expliqué plus haut
    const double I0       = 0.8;
    const double S_source = (2*200.0) * (2*200.0);
    const double t_acqui  = 100;
    const int    N_MUONS  = (int)(I0 * S_source * t_acqui);

    std::cout << "Muons générés : " << N_MUONS << "\n";

    Plan plan1, plan2; 
    plan1.x = 5;   plan1.L = 3;   plan1.l = 3;   plan1.n = 30;   plan1.m = 30;
    plan2.x = 7;   plan2.L = 3;   plan2.l = 3;   plan2.n = 30;   plan2.m = 30;
    Objet cube;
    cube.cox = 3;   cube.coy = 0;   cube.coz = 0;   cube.taille = 3;

    Histogramme2D histo_ref, histo_obj;
    histo_ref.initialiser(20, 40);
    histo_obj.initialiser(20, 40);

    Histogramme1D histo_theta_ref, histo_phi_ref;
    Histogramme1D histo_theta_obj, histo_phi_obj;
    histo_theta_ref.initialiser(20, 0, M_PI/2.0);
    histo_phi_ref.initialiser(40, 0, 2*M_PI);
    histo_theta_obj.initialiser(20, 0, M_PI/2.0);
    histo_phi_obj.initialiser(40, 0, 2*M_PI);

    Histogramme1D histo_dtheta, histo_dphi;
    histo_dtheta.initialiser(50, -0.5, 0.5);
    histo_dphi.initialiser(50, -0.5, 0.5);

    int n_ref = 0, n_obj = 0;
    double somme_sigma_theta = 0, somme_sigma_phi = 0;
    double sigma_theta, sigma_phi;
    double somme_dtheta = 0, somme_dtheta2 = 0;
    double somme_dphi   = 0, somme_dphi2   = 0;

    for (int i = 0; i < N_MUONS; i++) {
        Muon mu;
        mu.generer();
        if (!plan1.est_touche(mu)) continue;
        if (!plan2.est_touche(mu)) continue;

        // Référence : tous les muons détectés
        histo_ref.remplir(mu.theta, mu.phi);
        histo_theta_ref.remplir(mu.theta);
        histo_phi_ref.remplir(mu.phi);
        n_ref++;

        // Avec objet : seulement ceux qui ne sont pas absorbés
        if (cube.est_absorbe(mu)) continue;

        double theta_reco, phi_reco;
        reconstruire_angles(plan1, plan2, mu, theta_reco, phi_reco);

        double dtheta = theta_reco - mu.theta;
        double dphi   = phi_reco   - mu.phi;

        if (dphi >  M_PI) dphi -= 2.0 * M_PI;
        if (dphi < -M_PI) dphi += 2.0 * M_PI;

        somme_dtheta  += dtheta;
        somme_dtheta2 += dtheta * dtheta;
        somme_dphi    += dphi;

        somme_dphi2   += dphi * dphi;

        histo_dtheta.remplir(dtheta);
        histo_dphi.remplir(dphi);

        incertitude_angulaire(plan1, plan2, mu, sigma_theta, sigma_phi);
        somme_sigma_theta += sigma_theta;
        somme_sigma_phi   += sigma_phi;

        histo_obj.remplir(mu.theta, mu.phi);
        histo_theta_obj.remplir(mu.theta);
        histo_phi_obj.remplir(mu.phi);
        n_obj++;
    }

    double moy_dtheta = somme_dtheta / n_obj;
    double moy_dphi   = somme_dphi   / n_obj;
    double resolution_theta = sqrt(somme_dtheta2/n_obj - moy_dtheta*moy_dtheta);
    double resolution_phi   = sqrt(somme_dphi2  /n_obj - moy_dphi  *moy_dphi);

    std::cout << "Détectés (ref)      : " << n_ref << "\n";
    std::cout << "Détectés (avec obj) : " << n_obj << "\n";
    std::cout << "Fraction            : " << (double)n_obj / N_MUONS << "\n";
    std::cout << "σ_theta moyen = "       << somme_sigma_theta / n_obj << " rad\n";
    std::cout << "σ_phi moyen   = "       << somme_sigma_phi   / n_obj << " rad\n";
    std::cout << "Résolution θ  = "       << resolution_theta << " rad\n";
    std::cout << "Résolution ϕ  = "       << resolution_phi   << " rad\n";

    histo_ref.ecrire("resultat/histogramme_ref.dat");
    histo_obj.ecrire("resultat/histogramme_obj.dat");
    histo_ref.comparer(histo_obj, "resultat/histogramme_diff.dat");
    histo_theta_ref.ecrire("resultat/histo1D_theta_ref.dat");
    histo_phi_ref.ecrire("resultat/histo1D_phi_ref.dat");
    histo_theta_obj.ecrire("resultat/histo1D_theta_obj.dat");
    histo_phi_obj.ecrire("resultat/histo1D_phi_obj.dat");
    histo_dtheta.ecrire("resultat/residus_theta.dat");
    histo_dphi.ecrire("resultat/residus_phi.dat");

    histo_ref.liberer();     histo_obj.liberer();
    histo_theta_ref.liberer(); histo_phi_ref.liberer();
    histo_theta_obj.liberer(); histo_phi_obj.liberer();
    histo_dtheta.liberer();  histo_dphi.liberer();

    // Significance vs t_acqui taille = 0.5m
    std::cout << "\nSignificance vs t_acqui...\n";
    std::ofstream f_tacqui("resultat/significance_vs_tacqui.dat");
    f_tacqui << "# t_acqui(s)   significance\n";

    double temps[] = {5, 10, 20, 30, 50, 100, 200, 300, 400, 500 }; // ajouter plus de valeur par la sutie, le temps est en seconde afin d'être homogène
    for (double t : temps) {
        double sig = simuler(t, 0.5);
        f_tacqui << t << "   " << sig << "\n";
        std::cout << "t=" << t << "s  ->  significance=" << sig << "\n";
    }

    // Significance vs taille pour t = 100s
    std::cout << "\nSignificance vs taille...\n";
    std::ofstream f_taille("resultat/significance_vs_taille.dat");
    f_taille << "# taille(m)   significance\n";

    double tailles[] = {0.1, 0.2, 0.3, 0.4, 0.5, 0.6, 0.7, 0.8, 0.9 , 1}; // ajter a liste
    for (double taille : tailles) {
        double sig = simuler(100.0, taille);
        f_taille << taille << "   " << sig << "\n";
        std::cout << "taille=" << taille << "m  ->  significance=" << sig << "\n";
    }

    return 0;
}