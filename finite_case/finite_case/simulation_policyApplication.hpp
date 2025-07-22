//
//  simulation_policyApplication.hpp
//  finite_case
//
//  Created by Stéphan on 02/10/2018.
//  Copyright © 2018 Stéphan. All rights reserved.
//

#ifndef simulation_policyApplication_hpp
#define simulation_policyApplication_hpp

#include "backward_resolution.hpp"
#include <iostream>
#include <math.h>
#include <map>
#include <iostream>
#include <math.h>
#include <map>
#include <random>
#include <fstream>
#include <sstream>
#include <unordered_map>
#include <unordered_set>
#include <set>
#include <vector>
#include <boost/functional/hash.hpp>
#include <boost/numeric/ublas/matrix.hpp>
#include <boost/numeric/ublas/io.hpp>
#include <boost/qvm/mat_operations.hpp>
#include <boost/numeric/ublas/vector.hpp>
#include <boost/numeric/ublas/vector_proxy.hpp>
#include <boost/numeric/ublas/triangular.hpp>
#include <boost/numeric/ublas/lu.hpp>

int Calcul_vitesse_OA_ETaches(map<int, vector<int> >  & ETaches_courant,vector<int> & vitesse_OA);

vector<vector<double> > testAlgo_simulation_et_calcul_vitesse_restreint(vector<vector<double> > & espace_detat_init,int T,int max_deadline,int max_period,vector<vector<double> > choix_action, bool dp, vector<vector<int> > & jobs_T,int max_deadline_res);
vector<double> simulation_restreint(int T,int max_deadline,int max_size,int max_vitesse,int max_period, vector<vector<double> > & espace_detat_init, vector<vector<vector<double> > > sortie_choix, bool dp, vector<vector<int>  > & jobs_T, bool tracer_courbe, int max_deadline_res);

vector<double> simulation_esp_restreint(int T,vector<double> p_size,int max_reduc,int max_deadline, int max_size,int max_vitesse,vector<vector<double> > & espace_detat_init,vector<double> p_deadline, vector<vector<vector<double> > > sortie_choix, int iteration, bool dp, vector<vector<double> > & jobs_T);
vector<double> simulationVI_esp_restreint(int T,vector<double> p_size,int max_reduc, int max_deadline,int max_size,int max_vitesse,vector<vector<double> > & espace_detat_init,vector<double> p_deadline, vector<vector<double> > sortie_choix, int iteration, bool dp, vector<vector<double> > & jobs_T);

vector<double> simulation(int T,vector<double> p,int max_deadline,int max_size,int max_vitesse,vector<vector<double> > & espace_detat_init,vector<double> p_offline, vector<vector<vector<double> > > sortie_choix, int iteration, bool dp, vector<vector<double>  > & jobs_T, bool tracer_courbe);
vector<double> simulationVI(int T,vector<double> p,int max_deadline,int max_size,int max_vitesse,vector<vector<double> > & espace_detat_init,vector<double> p_offline, vector<vector<double> > sortie_choix, int iteration, bool dp, vector<vector<double> > & jobs_T,bool tracer_courbe);

vector<vector<double> > testAlgo_simulation_et_calcul_vitesse_general(vector<vector<double> > & espace_detat_init,int T,int max_deadline,int max_period, vector<vector<double> > choix_action, bool dp, vector<vector<int> > & jobs_T,int max_deadline_res, bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger);
vector<double> simulation_general(bool affichage_resultat,int T,int max_deadline,int max_size,int max_vitesse,int max_period, vector<vector<double> > & espace_detat_init, vector<vector<vector<double> > > sortie_choix, bool dp, vector<vector<int>  > & jobs_T, bool tracer_courbe, int max_deadline_res, bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger);
vector<double> simulation_VI(double gamma,bool affichage_resultat,int T,int max_deadline,int max_size,int max_vitesse,int max_period,vector<vector<double> > & espace_detat_init, vector<vector<vector<double> > > sortie_choix, bool dp, vector<vector<int>  > & jobs_T, bool tracer_courbe, int res_max_deadline, bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger);


vector<vector<double> > testAlgo_simulation_et_calcul_vitesse_restreint_ktaches(vector<vector<int> > & espace_detat_init,int T,int max_deadline,int max_period, vector<vector<double> > choix_action, bool dp, vector<vector<int> > & jobs_T,int max_deadline_res);
vector<double> simulation_restreint_ktaches(int T,int max_deadline,int max_size,int max_vitesse,int max_period,vector<vector<int> > & espace_detat_init, vector<vector<vector<double> > > sortie_choix, bool dp, vector<vector<int> > & jobs_T, bool tracer_courbe,int max_deadline_res);


vector<double> simulation_restreint_ktachesQlearning(int T,int max_deadline,int max_size,int max_vitesse,int max_period,vector<vector<int> > & espace_detat_init, vector<int> & sortie_choix, bool dp, vector<vector<int> > & jobs_T, bool tracer_courbe,int max_deadline_res);
vector<double> simulation_Qlearning(double gamma, bool affichage_resultat,int T,int max_deadline,int max_size,int max_vitesse,int max_period,vector<vector<int> > & espace_detat_init, vector<int> & vitesse_gen, bool dp, vector<vector<int> > & jobs_T, bool tracer_courbe,int res_max_deadline,vector<int> & Etatvisiter);

vector<vector<vector<double> > > LORSCH_backward_resolution(double gamma,int T, map<int,vector<Job> > & matrix_job, int max_deadline,int max_size,int max_vitesse,int max_period,vector<vector<double> > & espace_detat_init);

vector<int> simulationVINonAgrege(vector<double> & size_proba, vector<double> & deadline_proba, vector<double> inter_arrival_time_proba, vector<vector<double>> & typeDeadline, vector<vector<double> > & Monitoring_vector,int max_speeds,int TailleMaxBuffer, vector<double> & Matrice_vitesse, int max_size, int max_deadline, int max_inter_arrival_time, vector<vector<vector<int> > > & state_space, int T, vector<vector<double> > & Stock_MDP_Lorch, vector<vector<double> > & Stock_MDP_OA, vector<int> & Vector_State_inter_arrival_time, int tailleListemin);

vector<vector<double> > testAlgoSimuVitApp(vector<vector<double> > & espace_detat_init,int T,int max_deadline,int max_period, vector<vector<double> > choix_action, vector<vector<int> > & jobs_T, bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger);

vector<vector<double> > testAlgoSimuVitAppHash(unordered_map<size_t,vector<int> > & espace_detat_init,int T,int maxD,int maxP, unordered_map<size_t,double > & choixVitesse, bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger,map<int,int> & listeD, map<int,int> & listeC);

vector<vector<double> > RealAlgoSimuVitAppHash(mt19937 generator,uniform_real_distribution<double> dis, map<int,vector<Job> > & matrix_job, unordered_map<size_t,vector<int> > & espace_detat_init,int T,int maxD,int maxP,int maxS,unordered_map<size_t,double > & choixVitesse, bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger,map<int,int> & listeD, map<int,int> & listeC);

#endif /* simulation_policyApplication_hpp */
