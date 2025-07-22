//
//  Learning.hpp
//  finite_case
//
//  Created by Stéphan on 02/10/2018.
//  Copyright © 2018 Stéphan. All rights reserved.
//

#ifndef Learning_hpp
#define Learning_hpp

#include "backward_resolution.hpp"
#include "print_functions.hpp"
#include <random>
#include <boost/functional/hash.hpp>
#include <unordered_map>

template<typename T>
struct hash : public std::unary_function<T, std::size_t> {
    std::size_t operator()(T const&) const;
};

vector<vector<int> > simulation_job_generale_mersennetwister(mt19937 & generator,uniform_real_distribution<double> & dis, map<int,vector<Job> > & matrix_job, int max_size,int max_deadline,int max_period, int T);
int Changement_Etat_Espace_Compact(vector<int> etat_prec, vector<int> & etat_suiv, int vitesse_courante, int ct, int dt);

// Calcul et enregistrement des coefficients min de la matrice et de la vitesse choisie à chaque état
int CalculMin_QlearningMatrix(vector<vector<double> > & Energie,vector<vector<double> > & MinEnergie,vector<vector<double> > & vitesse_choisie, vector<int> & VitesseMin);

// SMOOTH MINIMUM
int SmoothMinimum_QlearningMatrix(int indice_etat, vector<vector<double> > & Energie, vector<int> & VitesseMin, int vitesse_apprise);

/*** VERSION OU ON CHOISIT LA VITESSE SELON LE MIN(Q) à CHAQUE PAS ***/
int MinQ_Qlearning(double gamma,int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double> > & Energie,vector<vector<double> > & Energie_res, int & vitesse_apprise,vector<vector<double> > & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int> > & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<double> > & Matrice_transition, vector<vector<double> > & vitesse_choisie, vector<vector<double> > & MinEnergie,bool afficheEtat496, vector<vector<double> > & etat496);

/*** CAS VITESSES RANDOM \epsilon partie du temps  ***/
int MinQwithepsilon_Qlearning(double gamma,double epsilon, int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double> > & Energie,vector<vector<double> > & Energie_res, int & vitesse_apprise,vector<vector<double> > & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int> > & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<double> > & Matrice_transition, vector<vector<double> > & vitesse_choisie, vector<vector<double> > & MinEnergie,bool afficheEtat496, vector<vector<double> > & etat496);

/*** CAS VERSION ON UTILISE TOUTES LES VITESSES pour tout i et pour tout a ***/
int MinQ_prti_prta_Qlearning(mt19937 & generator,uniform_real_distribution<double> & dis,double gamma,int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double> > & Energie,vector<vector<double> > & Energie_res, int & vitesse_apprise,vector<vector<double> > & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int> > & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<double> > & Matrice_transition, vector<vector<double> > & vitesse_choisie, vector<vector<double> > & MinEnergie,bool afficheEtat496, vector<vector<double> > & etat496);

int calcul_OA_espace_compact(vector<int> & etat);
int calcul_OA_espace_gen(vector<int> & etat);
int QLearning_espace_compact(int nb_vitesses,mt19937 generator,uniform_real_distribution<double> dis, double discount_factor,int max_deadline,int max_size,int max_period, map<int, vector<Job> > matrix_job, int nb_simulation_apprentissage, vector<int> EnsembleVitesses, unordered_map<size_t,int> & VitesseChoisie_TableHachage, unordered_map<size_t,vector<int> > & Etat_TableHachage,unordered_map<size_t, int> & NbrePassage_TableHachage,vector<vector<double> > & espaceVI, vector<double> & vitesseVI, bool trace, map<int,vector<int> > & JobList, map<int,int> & deadline, map<int,int> & size);

int Apprentissage_Matrice_Transition(int NbreIterations,int nbre_taches,int max_deadline, int max_size, int max_period,  map<int,vector<Job> > & matrix_job, vector<vector<int> > & Espace_detat_reduit_appris, vector<vector<double> > & Matrice_transition, int max_vitesse, vector<int> & vitesse_gen);
int Apprentissage_Matrice_Transition_general(mt19937 generator,uniform_real_distribution<double> dis,double gamma, int max_deadline, int max_size, int max_period,  map<int,vector<Job> > & matrix_job, vector<vector<int> > & Espace_detat_reduit_appris, vector<vector<double> > & Matrice_transition, int max_vitesse, vector<int> & vitesse_gen, int nb_simulation_apprentissage, vector<int> & Etatvisiter,vector<vector<vector<double > > > & sortie_VI, vector<vector<double> > & Energie_BIS);

int Calcul_etat_suivant_espace_general_BIS(int indice_etat_prec, int deadline_tache, int taille_tache, int vitesse_pas_prec, vector<vector<int> > & espace_detat_init,vector<int> & VitesseMin, vector<int> & VitesseMax, vector<vector<double> > & Energie, vector<vector<int> > & nbre_passage, int max_deadline, int max_vitesse, vector<vector<double> > & MinEnergie, vector<vector<double> > & VitesseEnregistrer);

vector<double> Pct_Etat_visiter(int nb_vitesses, double discount_factor, map<int, vector<Job> > matrix_job, vector<vector<int> > & EspaceEtatTEST, vector<int> & VitesseGen, int max_speeds,vector<vector<int> > & espace_detat_initInt, int max_deadline, vector<int> PosEtat);
vector<double> CalculEnergieParEtat(int nb_vitesses, double discount_factor, map<int, vector<Job> > matrix_job, vector<vector<int> > & EspaceEtatTEST, vector<int> & VitesseGen, int max_speeds,vector<vector<int> > & espace_detat_initInt, int max_deadline, vector<int> PosEtat, vector<vector<int> > & espace_detat_bis2, vector<double> & PctEtatVisit, bool VI, vector<double> & EnergieOrdonnerProv_Specifique);

int QLearning_espace_compact_multiEtatsVisiter(vector<vector<int> > & EspaceEtat_MatrixProba,vector<int> & vitesse_gen_gen,vector<int> & VitesseGen_MatrixProb,vector<vector<double> > & espace_detat_init,vector<vector<int> > & espace_detat_bis2,vector<double> & EcartAvecOptimal,double valueVI0,int nb_vitesses,mt19937 generator,uniform_real_distribution<double> dis,double discount_factor,int max_deadline,int max_size,int max_period,map<int, vector<Job> > matrix_job,int nb_simulation_apprentissage, vector<int> EnsembleVitesses,unordered_map<size_t,int> & VitesseChoisie_TableHachage,unordered_map<size_t,vector<int> > & Etat_TableHachage, unordered_map<size_t,int> & NbrePassage_TableHachage,unordered_map<size_t,vector<double> > & Energie_TableHachage_Specifique,bool test_Specifique, vector<vector<double > > & SortieValueNrjParIteration, vector<vector<double> > & ConvergenceRate);

int CalculTauxConvergence(bool type,bool ApprentissagePmatrix, unordered_map<size_t,int> & VitesseChoisie_TableHachage, unordered_map<size_t,vector<int> > & Etat_TableHachage, vector<vector<double> > & espace_detat_init, vector<vector<int> > & espace_detat_bis2, int max_deadline, vector<int> & vitesse_gen_gen,vector<int> & VitesseGen_MatrixProb, int nb_vitesses,double discount_factor, map<int, vector<Job> > & matrix_job,  int max_speeds, int max_deadlines,vector<vector<int> > & EspaceEtat_MatrixProba, vector<vector<double > > & SortieValueNrjParIteration);

int functionhachage(const vector<int> &V);


#endif /* Learning_hpp */
