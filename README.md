# Muon Tomography Simulation (Monte Carlo)

A C++ Monte Carlo simulation and Python visualization suite modeling cosmic-ray muon absorption tomography (muography). Developed for the *Analyse numérique et calcul scientifique* course in the **Licence 3 de Physique (2025–2026)** at the **UFR de Physique et Ingénierie, University of Strasbourg**.

## Physics & Methodology

* **Monte Carlo Generation:** Uniform angular sampling ($\theta \in [0, \pi/2]$, $\phi \in [0, \pi]$) over a source plane with cosmic muon flux $I_0 = 0.8\text{ cm}^{-2}\text{s}^{-1}$.
* **Detector & Interaction:** Ray-plane intersection across segmented detectors and stochastic Beer-Lambert absorption ($P = e^{-d/D}$, $D = 4\text{ m}$) through a solid or hollow target cube.
* **Reconstruction & Statistics:** Track reconstruction $(\theta_{\text{reco}}, \phi_{\text{reco}})$ from hit segments, analytical error propagation ($\sigma_\theta, \sigma_\phi$), and statistical significance mapping $(N_{\text{ref}} - N_{\text{obj}})/\sqrt{N_{\text{ref}}}$.

## Repository Structure

```text
muon_tomographie/
├── Makefile              # Build automation (make, make clean, make zip)
├── main.cpp              # Main Monte Carlo loop, parameters, and parametric studies
├── plot.py               # Python visualization script (requires numpy, matplotlib)
├── include/              # C++ headers (muon.h, detecteur.h, objet.h, histogramme.h, reconstruction.h)
├── src/                  # C++ source files
├── build/                # Compiled executable (generated)
└── resultat/             # Output .dat datasets and .png figures (generated)
```

## Usage

### 1. Compilation
Compile the project from the root directory using `g++` (C++11+) and `make`:
```bash
make
```
*Note: Simulation parameters (`t_acqui`, detector dimensions/segmentation, target coordinates/size) can be adjusted directly in `main.cpp` and `include/muon.h` prior to compilation.*

### 2. Execution
Run the simulation to print summary statistics (detection efficiency, angular uncertainties/resolutions, parametric scaling) and output space-separated `.dat` files to `resultat/`:
```bash
./build/muon_tomographie
```
* **2D/1D Angular Counts & Significance:** `histogramme_*.dat`, `histo1D_*.dat`
* **Reconstruction Residuals ($\Delta\theta, \Delta\phi$):** `residus_theta.dat`, `residus_phi.dat`
* **Parametric Studies:** `significance_vs_tacqui.dat`, `significance_vs_taille.dat`

### 3. Visualization
Generate the four summary plots (`comparaison.png`, `histogrammes_1D.png`, `residus_angulaires.png`, `etude_parametrique.png`) in `resultat/`:
```bash
python3 plot.py
```

## Credits & References

* **Author:** Jonas François (`jonas.francois@etu.unistra.fr`)
* **Supervision & Course:** Supervised by **Quentin Bonnefoy** — *Analyse numérique et calcul scientifique*, Licence 3 de Physique (2025–2026), UFR de Physique et Ingénierie, Université de Strasbourg.
* **Reference:** R. Alkofer, *Computational Methods in Particle Physics*, University of Graz (2020).
