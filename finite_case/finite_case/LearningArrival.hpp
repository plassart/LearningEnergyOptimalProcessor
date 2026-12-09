//
//  LearningArrival.hpp
//  finite_case
//
//  Created by Stéphan on 26/05/2020.
//  Copyright © 2020 Stéphan. All rights reserved.
//

#ifndef LearningArrival_hpp
#define LearningArrival_hpp

#include <stdio.h>
#include "parser.hpp"
#include "backward_resolution.hpp"
#include "Learning.hpp"
#include "output_R.hpp"
#include "print_functions.hpp"
#include "WCET_Lorch_MDP.hpp"
#include "parserTraces.hpp"
#include "simulation_policyApplication.hpp"

// int functionhachage(const vector<int> &V);

//double spanProbaMatrix(unordered_map<size_t, double> & Energie_MatrixProba, unordered_map<size_t, double> & Energie_MatrixProbaPREC,double epsilonProba_VI);
double spanProbaMatrix(vector<double> & Energie_MatrixProba, vector<double> & Energie_MatrixProbaPREC,double epsilonProba_VI);

bool comparaison_boucle_ProbaMatrix(unordered_map<size_t, double> & Energie_MatrixProba, unordered_map<size_t, double> & Energie_MatrixProbaPREC,double epsilonProba_VI);

int ApplicationVitesse(bool trace, vector<vector<int> > & EcheanceTailleMDP,double vitessecourante, map<int,int> listeC, map<int,int> listeD);
int ShiftAjout(vector<vector<int> > & EcheanceTailleMDP,int taille,int deadline);
int ShiftAjoutMultiJob(vector<vector<int> > & EcheanceTailleMDP,vector<vector<int> > & job_arrive, map<int,int> listeD);
int CalculEtatMDP(vector<vector<int> > & EcheanceTailleMDP,map<int,int> & listeD, map<int,int> & listeC, int maxD, vector<int> & EtatMDP);
int CalculEtatOA(vector<vector<int> > & EcheanceTailleOA,map<int,int> & listeD, map<int,int> & listeC, int maxD, vector<int> & EtatOA);

//vector<vector<double> > RealAlgoSimuVitAppHash(mt19937 generator,uniform_real_distribution<double> dis, map<int,vector<Job> > & matrix_job, unordered_map<size_t,vector<int> > & espace_detat_init,int T,int maxD,int maxP,int maxS,unordered_map<size_t,double > & choixVitesse, bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger,map<int,int> & listeD, map<int,int> & listeC, int TimeStepArrivalDate);
vector<vector<double> > RealAlgoSimuVitAppHash(mt19937 generator,uniform_real_distribution<double> dis, map<int,vector<Job> > & matrix_job, vector<vector<int> > & espace_detat_init, vector<vector<double> > & espaceVI, int T,int maxD,int maxP,int maxS,vector<double> & choixVitesse, vector<vector<vector<double> > > & sortie_VI, bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger,map<int,int> & listeD, map<int,int> & listeC, int TimeStepArrivalDate, vector<vector<int> > & EspaceEtatHashOPT, vector<double> & ValueHashOPT, vector<double> & SpeedHashOPT, double discount_factor);


//int Apprentissage_Matrice_proba_Justearrive(mt19937 generator,uniform_real_distribution<double> dis,int nbSimu,vector<vector<double> > & espaceEtat,double discfact, int maxP, int maxC, int maxD, int maxS, map<int,vector<Job> > & matrix_job, unordered_map<size_t,vector<int> > & EspaceEtatHash,  unordered_map<size_t,double> & ValueHash,unordered_map<size_t,double> & SpeedHash,unordered_map<size_t,double> & VitesseGen_MatrixProb, double epsProba, double epsVI, bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger, int TimeStepArrivalDate);
int Apprentissage_Matrice_proba_Justearrive(mt19937 generator,uniform_real_distribution<double> dis,int nbSimu,vector<vector<double> > & espaceEtat,double discfact, int maxP, int maxC, int maxD, int maxS, map<int,vector<Job> > & matrix_job, vector<vector<int> > & EspaceEtatHash, vector<double> & ValueHash, vector<double> & SpeedHash, vector<vector<int> > & EspaceEtatHashOPT, vector<double> & ValueHashOPT, vector<double> & SpeedHashOPT, vector<double> & VitesseGen_MatrixProb, double epsProba, double epsVI, bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger,int TimeStepArrivalDate,vector<map<int, vector<Job> > > ResJob, vector<double> & probadiffApp);

#endif /* LearningArrival_hpp */
