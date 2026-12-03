import numpy as np
import matplotlib.pyplot as plt

N_THETA, N_PHI = 20, 40

# Chargement des données dans les .dat
ref    = np.loadtxt("resultat/histogramme_ref.dat",  comments="#")
obj    = np.loadtxt("resultat/histogramme_obj.dat",  comments="#")
diff   = np.loadtxt("resultat/histogramme_diff.dat", comments="#")
dtheta = np.loadtxt("resultat/residus_theta.dat",    comments="#")
dphi   = np.loadtxt("resultat/residus_phi.dat",      comments="#")
t1d_theta_ref = np.loadtxt("resultat/histo1D_theta_ref.dat", comments="#")
t1d_phi_ref   = np.loadtxt("resultat/histo1D_phi_ref.dat",   comments="#")
t1d_theta_obj = np.loadtxt("resultat/histo1D_theta_obj.dat", comments="#")
t1d_phi_obj   = np.loadtxt("resultat/histo1D_phi_obj.dat",   comments="#")

Z_ref  = ref[:,  2].reshape(N_THETA, N_PHI)
Z_obj  = obj[:,  2].reshape(N_THETA, N_PHI)
Z_diff = diff[:, 2].reshape(N_THETA, N_PHI)

# histogrammes 2D 
fig1, axes1 = plt.subplots(1, 3, figsize=(15, 4))

im0 = axes1[0].imshow(Z_ref, aspect='auto', extent=[0, 2*np.pi, np.pi/2, 0])
axes1[0].set_title("Sans objet")
axes1[0].set_xlabel("phi (rad)")
axes1[0].set_ylabel("theta (rad)")
plt.colorbar(im0, ax=axes1[0], label="Comptage")

im1 = axes1[1].imshow(Z_obj,  aspect='auto', extent=[0, 2* np.pi, np.pi/2, 0])
axes1[1].set_title("Avec objet")
axes1[1].set_xlabel("phi (rad)")
plt.colorbar(im1, ax=axes1[1], label="Comptage")

im2 = axes1[2].imshow(Z_diff, aspect='auto', extent=[0, 2 *np.pi, np.pi/2, 0],
                      cmap='RdBu_r')
axes1[2].set_title("Significance (N_ref - N_obj) / √N_ref")
axes1[2].set_xlabel("phi (rad)")
plt.colorbar(im2, ax=axes1[2], label="σ")

plt.tight_layout()
plt.savefig("resultat/comparaison.png")

# histogrammes 1D theta
fig2, axes2 = plt.subplots(1, 2, figsize=(12, 4))

axes2[0].bar(t1d_theta_ref[:, 0], t1d_theta_ref[:, 1],
             width=t1d_theta_ref[1, 0] - t1d_theta_ref[0, 0],
             color='steelblue', alpha=0.6, label='Sans objet')
axes2[0].bar(t1d_theta_obj[:, 0], t1d_theta_obj[:, 1],
             width=t1d_theta_obj[1, 0] - t1d_theta_obj[0, 0],
             color='tomato', alpha=0.6, label='Avec objet')
axes2[0].set_xlabel("θ (rad)")
axes2[0].set_ylabel("Comptage")
axes2[0].set_title("Taux de comptage vs θ")
axes2[0].legend()

axes2[1].bar(t1d_phi_ref[:, 0], t1d_phi_ref[:, 1],
             width=t1d_phi_ref[1, 0] - t1d_phi_ref[0, 0],
             color='steelblue', alpha=0.6, label='Sans objet')
axes2[1].bar(t1d_phi_obj[:, 0], t1d_phi_obj[:, 1],
             width=t1d_phi_obj[1, 0] - t1d_phi_obj[0, 0],
             color='tomato', alpha=0.6, label='Avec objet')
axes2[1].set_xlabel("ϕ (rad)")
axes2[1].set_ylabel("Comptage")
axes2[1].set_title("Taux de comptage vs ϕ")
axes2[1].legend()

plt.tight_layout()
plt.savefig("resultat/histogrammes_1D.png")

# résidus angulaires
fig3, axes3 = plt.subplots(1, 2, figsize=(12, 4))

axes3[0].bar(dtheta[:, 0], dtheta[:, 1],
             width=dtheta[1, 0] - dtheta[0, 0], color='steelblue')
axes3[0].set_xlabel("Δθ (rad)")
axes3[0].set_ylabel("Comptage")
axes3[0].set_title("Résidu angulaire θ")

axes3[1].bar(dphi[:, 0], dphi[:, 1],
             width=dphi[1, 0] - dphi[0, 0], color='tomato')
axes3[1].set_xlabel("Δϕ (rad)")
axes3[1].set_ylabel("Comptage")
axes3[1].set_title("Résidu angulaire ϕ")

plt.tight_layout()
plt.savefig("resultat/residus_angulaires.png")

# plot en fonct° des parametres tacqui ou taille
tacqui = np.loadtxt("resultat/significance_vs_tacqui.dat", comments="#")
taille = np.loadtxt("resultat/significance_vs_taille.dat", comments="#")

fig4, axes4 = plt.subplots(1, 2, figsize=(12, 4))

axes4[0].plot(tacqui[:, 0], tacqui[:, 1], 'o-', color='steelblue')
axes4[0].axhline(y=3, color='red', linestyle='--', label='3σ')
axes4[0].set_xlabel("Temps d'acquisition (s)")
axes4[0].set_ylabel("Significance (σ)")
axes4[0].set_title("Significance vs temps d'acquisition")
axes4[0].legend()

axes4[1].plot(taille[:, 0], taille[:, 1], 'o-', color='tomato')
axes4[1].axhline(y=3, color='red', linestyle='--', label='3σ')
axes4[1].set_xlabel("Taille du cube (m)")
axes4[1].set_ylabel("Significance (σ)")
axes4[1].set_title("Significance vs taille de l'objet")
axes4[1].legend()

plt.tight_layout()
plt.savefig("resultat/etude_parametrique.png")

plt.show()