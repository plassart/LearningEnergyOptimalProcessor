//
//  main.cpp
//  finite_case
//
//  Created by Stéphan on 02/05/2017.
//  Copyright © 2017 Stéphan. All rights reserved.
//

//#define BOOST_UBLAS_NDEBUG 1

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
//#include </usr/local/include/omp.h>

//#include </usr/local/include/boost/filesystem.hpp>
//#include </usr/local/include/boost/system/error_code.hpp>
//#define BOOST_NO_SCOPED_ENUMS
//#include "/usr/local/include/boost/filesystem.hpp"
//#undef BOOST_NO_SCOPED_ENUMS

#include "parser.hpp"
#include "backward_resolution.hpp"
#include "Learning.hpp"
#include "output_R.hpp"
#include "print_functions.hpp"
#include "WCET_Lorch_MDP.hpp"

#include "parserTraces.hpp"

#include "shortest_path.hpp"


//using namespace boost::filesystem;

//#define RESTREINT FALSE
//#define LORSCH
//#define GENERAL

#define LORCH_COMPARISON true
#define REDUCTION_CASE_kjobs false
#define REDUCTION_CASE_kjobs_AND_Last false
#define LEARNING false
#define EXECUTION_TIME_COMPARISON false
#define TRACESAnalysis false

int TestGeneral(int nb_pas_iterationt, mt19937 generator,uniform_real_distribution<double> dis,int max_size, int max_deadline, int T, int max_speeds, int max_period, map<int, vector<Job> > matrix_job, map<int, vector<Job> > res_matrix_job,int sample, bool cas_reduit, int res_max_deadline,int reduction_deadline, int nb_pas_iteration);
int RandomisatioMatrixJob(map<int, vector<Job> > & matrix_job,int & max_deadline, int & max_size, int & maxViewDeadline, int & maxViewSize);


vector<vector<double> > Resultat_sortie;
vector<bool> QlmeilleurOA;
vector<map<int, vector<Job> > > Resultat_JobExecuter;
vector<vector<double> > EcartAvecOptimal;
vector<double> GainMatriceProbabiliteApprise;
vector<double> nbreIterationMatriceProba;
vector<vector<vector<double > > > EnsSortieValueNrjParIterationProbabilite, EnsSortieValueNrjParIterationQlearning;


int main(int argc, const char * argv[]) {
        
        //        /******************************************************/
        //        /* SHORTEST PATH TEST                                 */
        //        /******************************************************/
        //                Shortest_path_example();
        
        //        float temps;
        //        clock_t t1, t2,t1bis,t2bis;
        
        /******************************************************/
        /* RECUPERATION des données du fichier de config      */
        /******************************************************/
        if (argv[1] == NULL) {
                std::cout<<"Erreur : il n'y a pas de nom de fichier passé en paramètre"<<std::endl;
                return 1;
        }
        string test_file = argv[1];
        
        HashParam M = init_hash_map (test_file.c_str());
        int T, sample, max_speeds, reduction_deadline;
        //        nb_pas_Qlearning;
        vector<int> * offset; vector<int> * period; vector<int> * size; vector<int> * deadline;
        vector<double> * arrival_rate;
        set_from_map (M, "maturity", T);
        set_from_map (M, "sample", sample);
        set_from_map (M, "maximal speeds processor", max_speeds);
        set_from_map (M, "maximal deadline reduction", reduction_deadline);
        //set_from_map (M, "PASQlearning", nb_pas_Qlearning);
        
        // Chaque case du vecteur corrspond à une tache différente
        set_from_map (M, "offset", &offset);
        set_from_map (M, "deadline", &deadline);
        set_from_map (M, "period", &period);
        set_from_map (M, "size", &size);
        set_from_map (M, "arrival rate", &arrival_rate);
        //        set_from_map (M, "execution time rate", &execution_time_rate);
        
        /**** @TODO analyse de la trace, file parserTraces.cpp
         #if TRACESAnalysis
         AnalyseTraces()
         return 0;
         #endif
         ****/
        
        /**********************************************************************/
        /* Analyse des données et initialisation                              */
        /**********************************************************************/
        int max_deadline = *max_element((*deadline).begin(), (*deadline).end()); // Recuperer max_deadline
        int max_size = *max_element((*size).begin(),(*size).end()); // Recuperer max_size
        //        int max_offset = *max_element((*offset).begin(), (*offset).end());
        int max_period = *max_element((*period).begin(), (*period).end());
        
        map<int, vector<Job> > matrix_job; // Map clé: offset et vector<vector<int> > : taille (nombre de tache de même offset),deadline, arrival rate
        
        /*********************************************************************/
        /* Struct : Job                                                      */
        /* Size, Deadline, Arrival_rate                                      */
        /*********************************************************************/
        Job job_test;
        vector<Job> ens_job, reste_ens_job;
        map<int,vector<Job> >::iterator it;
        for (int i=0; i<(int)(*offset).size();i++) {
                job_test.period=(*period)[i];
                job_test.taille=(*size)[i];
                job_test.deadline=(*deadline)[i];
                job_test.arrival_rate=(*arrival_rate)[i];
                job_test.execution_time_rate = 0.7;
                
                it = matrix_job.find((*offset)[i]);
                if (it!=matrix_job.end()) {
                        reste_ens_job = matrix_job[(*offset)[i]];
                        reste_ens_job.push_back(job_test);
                        matrix_job[(*offset)[i]] = reste_ens_job;
                } else {
                        ens_job.push_back(job_test);
                        matrix_job[(*offset)[i]] = ens_job;
                }
                reste_ens_job.clear();
                ens_job.clear();
                if (!(reste_ens_job.empty() && ens_job.empty())) {
                        return 1;
                }
        }
        
        bool cas_reduit= true;//(max_deadline>reduction_deadline);
        bool cas_k = true;
        //        bool cas_kpremiere_tache=true;
        
        /*********************************************************************/
        /* LORCH + MDP                                                       */
        /*********************************************************************/
        int bound_M = 2*max_deadline;
        
#if LORCH_COMPARISON
        // CASE 1, ET unkown and WCET known => file WCET_Lorch_MDP
        Comparaison_Lorch_MDP(max_size,max_deadline,bound_M,max_speeds);
        
        //        /*********************************************************************/
        //        /* LORCH                                                             */
        //        /*********************************************************************/
        //#ifdef LORSCH
        //        /*********************************************************************/
        //        vector<vector<double> > espace_detat_bis, espace_detat_init;
        //        espace_detat_init = creation_espace_detat(max_size,max_deadline,espace_detat_bis);
        //        cout << "taille de l'espace detat " << espace_detat_init.size() << endl;
        //        for (int i = 0; i < (int)espace_detat_init.size();i++) {
        //                cout << i << endl;
        //                cout << espace_detat_init[i];
        //        }
        //        
        //        vector<vector<vector<double> > > sortie_backward, sortie_VI;
        //        
        //        cout << "backward resolution " << endl;
        //        sortie_backward = LORSCH_backward_resolution( T, matrix_job , max_deadline, max_size, max_speeds, max_period, espace_detat_init);
        //        
        //        cout << "value iteration " << endl;
        //        sortie_VI = value_iteration(matrix_job, max_deadline,max_size,max_speeds,max_period,espace_detat_init);
        //        //        sortie_VI = sortie_backward;
        //        sortie_backward = sortie_VI;
        
        
        //        /*************************************************************************/
        //        // PARTIE SIMULATION
        //        /*************************************************************************/
        //        srand(1000);
        //        bool tracer_courbe = true;
        //        
        //        // PARTIE SIMULATION
        //        vector<vector<double> > sortie_gen_DP,sortie_gen_VI;
        //        vector<double> sortie_simulation_DP,sortie_simulation_VI,sortie_simulation_Qlearning;
        //        bool dp=true,vi=false; bool dp3=true; bool tracer_courb3 =true;
        //        vector<vector<int> > jobs_T;
        //        
        //        /*************************************************************************/
        //        // @TODO function qui effectue le calcul avce le dernier pas
        //        /*************************************************************************/
        //        
        //        for (int k=0; k< sample; k++) {
        //                cout << "========== SAMPLE ========== " << k << endl;
        //                if (cas_reduit) {
        //                        jobs_T = simulation_job_generale( res_matrix_job,  max_size, max_deadline, max_period, T);
        //                } else {
        //                        jobs_T = simulation_job_generale( matrix_job,  max_size, max_deadline, max_period, T);
        //                }
        //                cout << "jobs: " << jobs_T << endl;
        //                //                sortie_simulation_DP = simulation_general( T, max_deadline, max_size, max_speeds,max_period, espace_detat_init,sortie_backward, dp,jobs_T,tracer_courbe,res_max_deadline);
        //                //                if (tracer_courbe)
        //                //                        cout << "value DP : online " << sortie_simulation_DP[0] << "  OA  " << sortie_simulation_DP[1] << endl;
        //                sortie_simulation_VI =  simulation_VI(T,max_deadline,max_size,max_speeds,max_period,espace_detat_init,sortie_VI, vi, jobs_T,tracer_courbe,max_deadline);
        //                // @TODO simulation generale Qlearning
        //                sortie_simulation_Qlearning = simulation_Qlearning( T, max_deadline, max_size, max_speeds,max_period, Espace_detat_reduit_appris_gen,vitesse_gen_gen, dp3,jobs_T,tracer_courb3,reduction_deadline);
        //                
        //                sortie_simulation_DP = sortie_simulation_VI;
        //                if (tracer_courbe)
        //                        cout << "value VI : online " << sortie_simulation_VI[0] << "  OA  " << sortie_simulation_VI[1] << endl;
        //                if (tracer_courb3)
        //                        cout << "value Qlearning : online " << sortie_simulation_Qlearning[0] << "  OA  " << sortie_simulation_Qlearning[1] << endl;
        //                //@TODO TO ADD                sortie_simulation_DP3 = simulation_restreint_ktachesQlearning( T, max_deadline, max_size, max_speeds,max_period, Espace_detat_reduit_appris,vitesse_gen, dp3,jobs_T3,tracer_courb3,reduction_deadline);
        //                sortie_gen_DP.push_back(sortie_simulation_DP);
        //                sortie_gen_VI.push_back(sortie_simulation_VI);
        //                sortie_simulation_DP.erase(sortie_simulation_DP.begin(), sortie_simulation_DP.end());
        //                sortie_simulation_VI.erase(sortie_simulation_VI.begin(), sortie_simulation_VI.end());
        //                jobs_T.erase(jobs_T.begin(), jobs_T.end());
        //        }
        //        cout << "================ AFFICHAGE RESULTATS ================" << endl;
        //        int affichage = 0;
        //        bool int_conf_index = false;
        //        Affichage_resultat(sortie_gen_DP,sortie_gen_VI, sample, T, affichage, int_conf_index);
        //        cout << "bonjour " << endl;
        //        cout << endl;
        
        /*********************************************************************************************************************************************************************/
        /**          PARTIE REDUIT  CAS (m première tache, pas \Delta)                                                                                                      **/
        /** creation de lespace detat, m taches avec (c,delta) entre 0 et C et 0 et delta + le dernier pas w(\Delta) compris entre 0 et C\Delta                             **/
        /*********************************************************************************************************************************************************************/
#elif REDUCTION_CASE_kjobs_AND_Last
        if (cas_kpremiere_tache) {
                //@TODO prendre en compte le nombre de taches
                int nbre_taches = 2;
                /**** REDUCTION DE LESPACE DETAT AVEC k JOBS ET LE DERNIER PAS ****/
                // CREATION DE LESPACE DETAT UTILISER
                vector<vector<int> > Espace_detat_reduit_kpremieresTaches;
                // Création de l'espace detat reduit pour k taches et le dernier pas => variable Espace_detat_reduit_kpremieresTaches
                for (int j=0; j<nbre_taches;j++) {
                        vector<vector<int> > Espace_cree;
                        // @TODO distinguer le cas j=nbre_tache
                        // @DONE Creation de lespace detat [c(1),d(1),c(2),d(2),c(\Delta),\Delta]
                        creation_etat_restreint_ktaches( max_deadline,max_size,nbre_taches,Espace_cree,j);
                        Espace_detat_reduit_kpremieresTaches.insert(Espace_detat_reduit_kpremieresTaches.end(), Espace_cree.begin(),Espace_cree.end());
                        Espace_cree.clear();
                }
                // ajout du dernier cas specifique x=(0,0,0,0,0)
                vector<int> ajout_vect;
                for (int j=0; j<nbre_taches*2+1; j++)
                        ajout_vect.push_back(0);
                Espace_detat_reduit_kpremieresTaches.insert(Espace_detat_reduit_kpremieresTaches.end(), ajout_vect);
                
                int value =0;
                for (vector<vector<int> >::iterator it = Espace_detat_reduit_kpremieresTaches.begin(); it<Espace_detat_reduit_kpremieresTaches.end(); it++) {
                        if ((*it)[1]==3 && (*it)[3]==3) {
                                // @TOADD ??
                                value++;
                        }
                }
                /*** En dessous de nb_taches on fait appel a test, et on fait:                                                        ***/
                /*** Rajout dune taille aléatoire entre 0 et max(wdelta-sommeCi, C) et une deadline supérieur à la derniere deadline. ***/
                //                // @TOADD
                //                vector<int> test; test.push_back(0);test.push_back(0);test.push_back(3);test.push_back(2);test.push_back(3);
                //                cout << test;
                //                vector<vector<int> >::iterator it = find(Espace_detat_reduit_kpremieresTaches.begin(),Espace_detat_reduit_kpremieresTaches.end(),test);
                //                vector<int> Tc; Tc.push_back(6);Tc.push_back(2);
                //                cout <<(int)(it-Espace_detat_reduit_kpremieresTaches.begin()) << endl;
                //                recherche_etat_suiv_restreint_ktaches((int)(it-Espace_detat_reduit_kpremieresTaches.begin()), 0, 0, Tc, 11, Espace_detat_reduit_kpremieresTaches);
                
                /** @TODO simulation pour connaitre la transition d'un etat à l'autre comme avant sauf que:         **/
                /** - quand on est dans un etat, en 0 on enregistre letat dans lequel on est:                       **/
                /** - la tache qui arrive (si elle a besoin d'être enregitré) et l'état suivant dans lequel on sera.**/
                vector<vector<int> > Etat_visiter,proba_k_restreintVide;
                vector<vector<vector<int> > > tache_rajouter;
                map<int,vector<double> > nb_tache_rajouter;
                
                /***** Apprentissage de la Matrice de Probabilite de Transition *****/
                vector<vector<int> > Espace_detat_reduit_appris;
                vector<vector<double> > Matrice_transition;
                vector<int> vitesse_gen;
                int max_vitesse = 25; // @TODO à remplacer par max_speeds
                
                /**** Apprentissage précédent / TEST   *************************************/
                /** 1) Simulation des jobs sur i itérations                               **/
                /** 2) Qlearning Apprentissage des vitesses et des Etats                  **/
                /** 3) Verifie que l'on a bien visité suffisament les etats               **/
                /***************************************************************************/
                int NbreIterations = 10000000; // Nbre detape du Qlearning
                Apprentissage_Matrice_Transition(NbreIterations, nbre_taches,max_deadline,max_size,max_period,matrix_job,Espace_detat_reduit_appris,Matrice_transition,max_vitesse,vitesse_gen);
                
                /***************************************************************************************************************************************************************/
                /***                          PARTIE SIMULATION, simulation_restreint_ktachesQlearning COME FROM Apprentissage_Matrice_Transition                            ***/
                /***************************************************************************************************************************************************************/
                
                /*** @TODO modifier pour comparer OA et Qlearning ***/
                bool tracer_courb3 = false;
                vector<vector<double> > sortie_gen_DP3,sortie_gen_VI3;
                vector<double> sortie_simulation_DP3,sortie_simulation_VI3;
                vector<vector<int> > jobs_T3;bool dp3=true;
                for (int k=0; k< sample; k++) {
                        if (k%1000==0)
                                cout << "========== SAMPLE ========== " << k << endl;
                        if (cas_reduit) {
                                // @TODO Remplacer le T par T-max_deadline
                                jobs_T3 = simulation_job_generale( matrix_job,  max_size, reduction_deadline, max_period, T);
                        } else {
                                jobs_T3 = simulation_job_generale( matrix_job,  max_size, max_deadline, max_period, T);
                        }
                        sortie_simulation_DP3 = simulation_restreint_ktachesQlearning( T, max_deadline, max_size, max_speeds,max_period, Espace_detat_reduit_appris,vitesse_gen, dp3,jobs_T3,tracer_courb3,reduction_deadline);
                        //                        if (tracer_courb)
                        //                                cout << "value DP : " << sortie_simulation_DP2;
                        //                        //                sortie_simulation_VI2 =  simulation_VI(T,max_deadline,max_size,max_speeds,max_period,espace_detat_init,sortie_VI, vi, jobs_T,tracer_courbe2,reduction_deadline);
                        //                        //                if (tracer_courbe2)
                        //                        //                        cout << "value VI : " << sortie_simulation_VI2;
                        sortie_gen_DP3.push_back(sortie_simulation_DP3);
                        //                        sortie_gen_VI2.push_back(sortie_simulation_VI2);
                        sortie_simulation_DP3.erase(sortie_simulation_DP3.begin(), sortie_simulation_DP3.end());
                        //                        sortie_simulation_VI2.erase(sortie_simulation_VI2.begin(), sortie_simulation_VI2.end());
                        //                        jobs_T2.erase(jobs_T2.begin(), jobs_T2.end());
                        //                        cout << "SORTIE" << endl;
                }
                int affichage3 = 1;
                bool int_conf_index3 = false;
                Affichage_resultat(sortie_gen_DP3,sortie_gen_VI3,sortie_gen_VI3, sample, T, affichage3, int_conf_index3, 0);
                cout << endl;
                //#endif
                
                /***************************************************************************/
                /***   COMPUTATION OF THE PROBABILITE OF THE NEXT JUMP, \ie the k+1th    ***/
                /***************************************************************************/
                
                int nb_simulation = 10000;
                /*** Calcul la proba (proba_k_restreint) de la quantité de travail du pas k+1 pour chaque etat, s -> proba_k_restreint[s] ***/
                Simulation_pas_suivant_iid_premier_pas(nb_simulation,T,max_deadline, max_size, max_period, reduction_deadline, matrix_job, proba_k_restreintVide,Espace_detat_reduit_kpremieresTaches,Etat_visiter,tache_rajouter,nb_tache_rajouter);
                cout << "Etat_vister " << endl; cout << Etat_visiter; cout << tache_rajouter;
                for (vector<vector<int> >::iterator it_etat_visiter = Etat_visiter.begin(); it_etat_visiter!=Etat_visiter.end();it_etat_visiter++)
                        (*it_etat_visiter).erase((*it_etat_visiter).begin());
                cout << "etat visiter simple " << Etat_visiter;
                
                
                vector<vector<vector<double> > > sortie_backward_reduit;
                t1bis = clock();
                sortie_backward_reduit = backward_resolution_reduit_ktaches( T, matrix_job, Etat_visiter,tache_rajouter,nb_tache_rajouter, reduction_deadline, max_deadline, max_size, max_speeds, max_period, Espace_detat_reduit_kpremieresTaches);
                
                t2bis = clock();
                temps = (float)(t2bis-t1bis)/CLOCKS_PER_SEC;
                cout << "temps (min): " << temps/60 << endl;
                
                /***************************************************************************************************************************************************************************/
                /***                          PARTIE SIMULATION, simulation_restreint_ktaches COME FROM backward_resolution_reduit_ktaches                                               ***/
                /***************************************************************************************************************************************************************************/
                
                bool tracer_courb = false;
                vector<vector<double> > sortie_gen_DP2,sortie_gen_VI2;
                vector<double> sortie_simulation_DP2,sortie_simulation_VI2;
                bool dp2=true;//vi2=false;
                vector<vector<int> > jobs_T2;
                for (int k=0; k< sample; k++) {
                        cout << "========== SAMPLE ========== " << k << endl;
                        if (cas_reduit) {
                                // @TODO Remplacer le T par T-max_deadline
                                jobs_T2 = simulation_job_generale( matrix_job,  max_size, reduction_deadline, max_period, T);
                        } else {
                                jobs_T2 = simulation_job_generale( matrix_job,  max_size, max_deadline, max_period, T);
                        }
                        cout << "jobs: " << jobs_T2 << endl;
                        sortie_simulation_DP2 = simulation_restreint_ktaches( T, max_deadline, max_size, max_speeds,max_period, Espace_detat_reduit_kpremieresTaches,sortie_backward_reduit, dp2,jobs_T2,tracer_courb,reduction_deadline);
                        //                        if (tracer_courb)
                        //                                cout << "value DP : " << sortie_simulation_DP2;
                        //                        //                sortie_simulation_VI2 =  simulation_VI(T,max_deadline,max_size,max_speeds,max_period,espace_detat_init,sortie_VI, vi, jobs_T,tracer_courbe2,reduction_deadline);
                        //                        //                if (tracer_courbe2)
                        //                        //                        cout << "value VI : " << sortie_simulation_VI2;
                        sortie_gen_DP2.push_back(sortie_simulation_DP2);
                        //                        sortie_gen_VI2.push_back(sortie_simulation_VI2);
                        sortie_simulation_DP2.erase(sortie_simulation_DP2.begin(), sortie_simulation_DP2.end());
                        //                        sortie_simulation_VI2.erase(sortie_simulation_VI2.begin(), sortie_simulation_VI2.end());
                        //                        jobs_T2.erase(jobs_T2.begin(), jobs_T2.end());
                        cout << "SORTIE" << endl;
                }
                int affichage = 1;
                bool int_conf_index = false;
                Affichage_resultat(sortie_gen_DP2,sortie_gen_VI2, sortie_gen_VI2, sample, T, affichage, int_conf_index,0);
        }
        
        /*************************************************************************/
        /*                PARTIE REDUIT  CAS (k, \Delta)                         */
        /*************************************************************************/
        //#elif REDUCTION_CASE_kjobs_AND_Last
        if (cas_reduit) {
                /*************************************************************************/
                /*                PARTIE ANALYSE RESTREINT                               */
                /*************************************************************************/
                vector<vector<double> > ens_espace_restreint_simu_bis,ens_espace_restreint_simu,ens_espace_restreint_simu_final; // ensemble des etats visités lors de la simulation
                ens_espace_restreint_simu = creation_espace_detat(2*max_size,reduction_deadline,ens_espace_restreint_simu_bis);
                int size_espace_detat_restreint_int = (int)ens_espace_restreint_simu.size();
                ens_espace_restreint_simu_final = Ajout_dernier_pas_espace_restreint(ens_espace_restreint_simu, max_deadline, max_size,reduction_deadline); // Complete l'espace detat pour rajouter le dernier pas qui varie entre 0 et max_size*max_deadline
                int size_espace_detat_restreint = (int)ens_espace_restreint_simu_final.size();
                cout << "espace restreint total: " <<  size_espace_detat_restreint << "/" << size_espace_detat_restreint_int << endl;
                
                map<int, vector<double> > proba_k_restreint; // Pour chaque etat (numéroté par int), associe un vecteur de proba de quantité de travail / ou bien "d'arrivée" de tache en k+1 => proba de W(k+1)-W(k)
                Simulation_pas_suivant_iid(max_deadline, max_size, max_period, reduction_deadline, matrix_job, proba_k_restreint); // Calcul la proba (proba_k_restreint) de la quantité de travail du pas k+1 pour chaque etat, s -> proba_k_restreint[s]
                //      Simulation_pas_suivant(ens_espace_restreint_simu_final, max_deadline, max_size, max_period, reduction_deadline, matrix_job, proba_k_restreint);
                //      New_job_probability_arrival(matrix_job,matrix_job_restreint,proba_k_restreint,reduction_deadline);
                
                cout << "Avant suppress " << ens_espace_restreint_simu_final.size() << endl; // Suppression des etats qui ne peuvent pas être visité, car vu dans wT-wk non vu dans lespace detat
                Etat_suppression( ens_espace_restreint_simu_final,proba_k_restreint);
                cout << "Après suppress " << ens_espace_restreint_simu_final.size() << endl;
                
                t1 = clock();
                vector<vector<vector<double> > > sortie_backward_reduit;
                cout << "backward resolution " << endl;
                sortie_backward_reduit = backward_resolution_reduit( T, matrix_job ,proba_k_restreint, reduction_deadline, max_deadline, max_size, max_speeds, max_period, ens_espace_restreint_simu_final);
                t2 = clock();
                temps = (float)(t2-t1)/CLOCKS_PER_SEC;
                cout << "temps (min): " << temps/60 << endl;
                
                /****************************************************************************************************************************************/
                /***                          PARTIE SIMULATION, simulation_restreint COME FROM backward_resolution_reduit                            ***/
                /****************************************************************************************************************************************/
                
                bool tracer_courbe2 = true;
                vector<vector<double> > sortie_gen_DP2,sortie_gen_VI2;
                vector<double> sortie_simulation_DP2,sortie_simulation_VI2;
                bool dp2=true;//vi2=false;
                vector<vector<int> > jobs_T2;
                for (int k=0; k< sample; k++) {
                        cout << "========== SAMPLE ========== " << k << endl;
                        if (cas_reduit) {
                                jobs_T2 = simulation_job_generale( matrix_job,  max_size, reduction_deadline, max_period, T);
                        } else {
                                jobs_T2 = simulation_job_generale( matrix_job,  max_size, max_deadline, max_period, T);
                        }
                        cout << "jobs: " << jobs_T2 << endl;
                        sortie_simulation_DP2 = simulation_restreint( T, max_deadline, max_size, max_speeds,max_period, ens_espace_restreint_simu_final,sortie_backward_reduit, dp2,jobs_T2,tracer_courbe2,reduction_deadline);
                        if (tracer_courbe2)
                                cout << "value DP : " << sortie_simulation_DP2;
                        //                sortie_simulation_VI2 =  simulation_VI(T,max_deadline,max_size,max_speeds,max_period,espace_detat_init,sortie_VI, vi, jobs_T,tracer_courbe2,reduction_deadline);
                        //                if (tracer_courbe2)
                        //                        cout << "value VI : " << sortie_simulation_VI2;
                        sortie_gen_DP2.push_back(sortie_simulation_DP2);
                        sortie_gen_VI2.push_back(sortie_simulation_VI2);
                        sortie_simulation_DP2.erase(sortie_simulation_DP2.begin(), sortie_simulation_DP2.end());
                        sortie_simulation_VI2.erase(sortie_simulation_VI2.begin(), sortie_simulation_VI2.end());
                        jobs_T2.erase(jobs_T2.begin(), jobs_T2.end());
                }
                int affichage2 = 1;
                bool int_conf_index2 = false;
                Affichage_resultat(sortie_gen_DP2,sortie_gen_VI2, sortie_gen_VI2, sample, T, affichage2, int_conf_index2,0);
        }
        /////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#endif
        
        map<int, vector<Job> > res_matrix_job;
        vector<vector<int> > proba_matrix, etat;
        vector<int> init; init.push_back(0);
        
        for (int i=0; i<reduction_deadline;i++) {
                etat.push_back(init);
        }
        for (int i=0; i<max_size*max_deadline;i++) {
                proba_matrix.push_back(init);
        }
        
        int res_max_deadline = max_deadline;
        // @TODO initialisation des booleen
        cas_reduit=false; 
        if (cas_reduit && cas_k) {
                map<int, vector<Job> > matrix_job_restreint;
                vector<Job> ens_job_restreint;
                
                // garde les probabilités d'arrivé pour les jobs inférieur à max_deadline_reduction
                for (int i=0; i<(int)matrix_job.size(); i++) {
                        for (int j=0; j<(int)matrix_job[i].size(); j++) {
                                if (matrix_job[i][j].deadline<reduction_deadline) {
                                        if ((int)matrix_job_restreint.size()<i) {
                                                ens_job_restreint.push_back(matrix_job[i][j]);
                                                matrix_job_restreint[i] = ens_job_restreint;
                                        } else {
                                                matrix_job_restreint[i].push_back(matrix_job[i][j]);
                                        }
                                }
                        }
                }
                
                int iter=0, borne=10000; vector<vector<int> > job_arrive; double somme_value=0; double somme_value_Delta=0;
                vector<double> value_simul(max_size*max_deadline,0);
                vector<double> value_simul_Delta(max_size*max_deadline,0);
                vector<double> proba_reduce_space_k,proba_reduce_space_Delta;
                if (max_deadline != reduction_deadline) { // simulation sur nbre_simul cas
                        while (iter < borne) {
                                // On simule sur \Delta-k pas de temps, \ie de 0 à \delta - k - 1 inclut
                                for (int i=0; i < max_deadline-reduction_deadline+1; i++) {
                                        // Simulation_job retourne un job de taille et de deadline fixés en fonction d'une proba déterminé. p => probba d'une arrivée de job a tout moment
                                        job_arrive = simulation_job_generale(matrix_job, max_size, max_deadline,max_period,1);
                                        //                                        cout << job_arrive << endl;
                                        // parcourir les etats avant reduction_deadline et les stocker
                                        for (int j=0;j<reduction_deadline; j++) {
                                                if (i+job_arrive[1][0] == j) {
                                                        etat[j].push_back(job_arrive[0][0]);
                                                } else {
                                                        etat[j].push_back(0);
                                                }
                                        }
                                        if (i+job_arrive[1][0] == max_deadline) {
                                                somme_value += job_arrive[0][0];
                                        }
                                        somme_value_Delta += job_arrive[0][0];
                                }
                                proba_matrix[somme_value_Delta].push_back(somme_value);
                                // cas pas k
                                value_simul.at(somme_value)++;
                                somme_value = 0;
                                // cas dernier pas
                                value_simul_Delta.at(somme_value_Delta)++;
                                somme_value_Delta = 0;
                                iter++;
                        }
                        // pour avoir les statistiques du pas k, on divise par nbre_simul
                        proba_reduce_space_k = value_simul/(double)borne;
                        proba_reduce_space_Delta = value_simul_Delta/(double)borne;
                }
                cout << "=================== PROBA d'arrivée de taches en k pour restreindre l'état ===================" << endl;
                cout << proba_reduce_space_k << endl;
                cout << proba_reduce_space_Delta << endl;
                
                Job nouvelle_tache;
                for (int i=0;i<(int)proba_reduce_space_k.size(); i++) {
                        if (proba_reduce_space_k[i]!=0) {
                                if (i != 0) {
                                        nouvelle_tache.deadline = reduction_deadline;
                                        nouvelle_tache.taille = i;
                                        nouvelle_tache.period = 1;
                                        nouvelle_tache.arrival_rate = proba_reduce_space_k[i];
                                        matrix_job_restreint[0].push_back(nouvelle_tache);
                                }
                        }
                }
                for (int i=0;i<(int)proba_reduce_space_Delta.size(); i++) {
                        if (proba_reduce_space_Delta[i]!=0) {
                                if (i != 0) {
                                        nouvelle_tache.deadline = max_deadline;
                                        nouvelle_tache.taille = i;
                                        nouvelle_tache.period = 1;
                                        nouvelle_tache.arrival_rate = proba_reduce_space_Delta[i];
                                        matrix_job_restreint[0].push_back(nouvelle_tache);
                                }
                        }
                }
                
                // tracer a et d
                //        job_arrive = simulation_job_generale( matrix_job,  max_size, max_deadline, max_period, T);
                //        
                //        /**********************************************************************************************/
                //        // tracer a et b
                //        /**********************************************************************************************/
                //        vector<double> a(T+max_deadline,0), d(T+max_deadline,0);
                //        a[0]= job_arrive[0][0];
                //        for (int i=1; i<T+max_deadline; i++) {
                //                if (i<T-max_deadline) {
                //                        a[i]=a[i-1]+job_arrive[0][i];
                //                } else {
                //                        a[i]=a[i-1];
                //                }
                //        }
                //        cout <<a;
                //        for (int i=1; i<T+max_deadline; i++) {
                //                //                cout <<"i " << job_arrive[0][i] << " " << job_arrive[0][i] << endl;
                //                if (i<T) {
                //                        int deb=i+job_arrive[1][i];
                //                        for (int j=deb; j<T+max_deadline; j++) {
                //                                d[j] = d[j] +job_arrive[0][i];
                //                        }
                //                } else {
                //                        d[i]=d[i-1];
                //                }
                //                //                cout << d;
                //        }
                
                /**********************************************************************************************/
                // Cas espace reduit pour la préparation permet d'avoir la sol pour backward et value_iteration
                /**********************************************************************************************/
                res_max_deadline = max_deadline;
                max_deadline = reduction_deadline;
                res_matrix_job = matrix_job;
                matrix_job=matrix_job_restreint;
                //ATTENTION @TODO choisir la bonne size 
                //                max_size=50; //Quel max_size choisir ?
        }
        
        //        srand(1000);
        
        //        mt19937 generator(123);
        //        uniform_real_distribution<double> dis(0.0, 1.0);
        //        for (int i=0; i< 100; i++) {
        //                double randomRealBetweenZeroAndOne = dis(generator);
        //                cout << "Random value: " << randomRealBetweenZeroAndOne << endl;
        //        }
        
        // générateur de MersenneTwister
        mt19937 generator(123);
        // distribution uniforme entre 0 et 1
        uniform_real_distribution<double> dis(0.0, 1.0);
        
        vector<int> nb_pas_iteration_tests(100,0); //5,10,20,50,100,200,300,500,1000
        
        vector<map<int, vector<Job> > > ResJob;
        vector<double> ResMaxDeadline, ResMaxSize;
        int initGraine = (unsigned)time(NULL);
        srand(100);
        cout << "time intialisation: " << initGraine << endl;
        
        for (int nb_pas_iterationt = 0; nb_pas_iterationt < nb_pas_iteration_tests.size(); nb_pas_iterationt++) {
                matrix_job.erase(matrix_job.begin(), matrix_job.end());
                int maxViewDeadline = 1;int maxViewSize = 1;
                RandomisatioMatrixJob(matrix_job, max_deadline, max_size,maxViewDeadline, maxViewSize);
                if (maxViewDeadline==2 && maxViewSize>=2) { // @DONE Verif qu'il y a bien des choix à faire
                        ResJob.push_back(matrix_job);
                        ResMaxDeadline.push_back(max_deadline);
                        ResMaxSize.push_back(max_size);
                        cout << "========= " << nb_pas_iterationt << " ========" << endl;
                } else {
                        cout << "NOK" << endl;
                }
        }
        for (int iT=0; iT<ResJob.size(); iT++) {
                for (map<int, vector<Job> >::iterator it_test = ResJob[iT].begin(); it_test != ResJob[iT].end(); it_test++) {
                        cout << "======= iteration: " << iT << endl;
                        for (int i=0; i<it_test->second.size(); i++)
                                cout << "("  <<  it_test->second[i].taille << "," << it_test->second[i].deadline << ")  => " << it_test->second[i].arrival_rate << endl;
                }
        }
        
        //        omp_set_num_threads(4);
        //num_threads(4)
        //#pragma omp parallel for
        for (int nb_pas_iterationt = 0; nb_pas_iterationt < ResJob.size(); nb_pas_iterationt++) {
                //                cout << "nbre itration QLEARNING : " << nb_pas_iteration_tests[nb_pas_iterationt] << endl;
                //                printf("Element %d traité par le thread %d \n",nb_pas_iterationt,omp_get_thread_num());
                TestGeneral(nb_pas_iterationt,generator,dis, ResMaxSize[nb_pas_iterationt],  ResMaxDeadline[nb_pas_iterationt],  T,  max_speeds, max_period,  ResJob[nb_pas_iterationt], res_matrix_job, sample,  cas_reduit,  res_max_deadline, reduction_deadline,nb_pas_iteration_tests[nb_pas_iterationt]);
        }
        cout << "Gain Apprentissage MAtrice: " << GainMatriceProbabiliteApprise << endl;
        cout << "nbreIteration: " << nbreIterationMatriceProba << endl;
        
        vector<double> PerteQLvsVI,GainQLvsOA,DiffSpec, PerteMatriceProbaVI,PerteMatriceProbaQl;
        vector<double> ResQl,ResVI,ResOA,ResMatriceProba;
        double SommeEcartAvecOptimalPct = 0, SommeEcartAvecOptimalValue = 0;
        for (int i=0; i<Resultat_sortie.size(); i++) {
                cout << "============ SIMU ============" << i << endl;
                cout << Resultat_sortie[i];
                if (QlmeilleurOA[i]) {
                        //                        cout << "OK" << endl;
                } else {
                        cout << "===> PROBLEME" << endl;
                }
                for (map<int, vector<Job> >::iterator it = Resultat_JobExecuter[i].begin(); it != Resultat_JobExecuter[i].end();it++) {
                        for (int i2=0; i2<it->second.size(); i2++) {
                                cout << "(" << it->second[i2].taille << "," << it->second[i2].deadline << ") => " << it->second[i2].arrival_rate << endl;
                        }
                }
                cout << "EcartAvecOptimal en % etat 0:  " << EcartAvecOptimal[i][0] << endl;
                cout << "EcartAvecOptimal en valeur  :  " << EcartAvecOptimal[i][1] << endl;
                
                PerteQLvsVI.push_back(100*(Resultat_sortie[i][2]-Resultat_sortie[i][3])/Resultat_sortie[i][3]); // Ql-VI/VI
                GainQLvsOA.push_back(100*(Resultat_sortie[i][0]-Resultat_sortie[i][2])/Resultat_sortie[i][2]); // OA-Ql/Ql
                PerteMatriceProbaVI.push_back(100*(Resultat_sortie[i][4]-Resultat_sortie[i][3])/Resultat_sortie[i][3]); // ProbaMatrice-VI/VI
                PerteMatriceProbaQl.push_back(100*(Resultat_sortie[i][0]-Resultat_sortie[i][4])/Resultat_sortie[i][4]); // OA-ProbaMatrice-/ProbaMatrice
                
                if (Resultat_sortie[i][0] != Resultat_sortie[i][3]) {
                        DiffSpec.push_back(100*(Resultat_sortie[i][0]-Resultat_sortie[i][2])/(Resultat_sortie[i][0]-Resultat_sortie[i][3])); // SQL-OA/(OA-VI)
                } else {
                        DiffSpec.push_back(0);
                }
                ResOA.push_back(Resultat_sortie[i][0]);
                ResQl.push_back(Resultat_sortie[i][2]);
                ResVI.push_back(Resultat_sortie[i][3]);
                ResMatriceProba.push_back(Resultat_sortie[i][4]);
        }
        
        // @TODO
        vector<vector<double> > Ens_EcartLQmoinsQ,Ens_coutdep0;
        vector<double> EcartLQmoinsQ,coutdep0;
        for (int i=0; i<EnsSortieValueNrjParIterationQlearning.size(); i++) {
                // Par job
                EcartLQmoinsQ.erase(EcartLQmoinsQ.begin(),EcartLQmoinsQ.end());
                coutdep0.erase(coutdep0.begin(),coutdep0.end());
                for (int jobi=0; jobi<EnsSortieValueNrjParIterationQlearning[i].size(); jobi++) {
                        EcartLQmoinsQ.push_back(EnsSortieValueNrjParIterationQlearning[i][jobi][2]);
                        coutdep0.push_back((Resultat_sortie[i][0]-EnsSortieValueNrjParIterationQlearning[i][jobi][1])/EnsSortieValueNrjParIterationQlearning[i][jobi][1]);// OA-Ql/Ql
                }
                Ens_EcartLQmoinsQ.push_back(EcartLQmoinsQ);
                Ens_coutdep0.push_back(coutdep0);
        }
        cout << "===== CAS QLEARNING =====" << endl;
        //        cout << "coutdep0 sur k iterations diff: " << endl;
        //        for (int i_aff=0; i_aff<Ens_EcartLQmoinsQ.size(); i_aff++) {
        //                cout << "ens" << i_aff << "<-c(" << Ens_coutdep0[i_aff];
        //        }
        //        cout << ")" << endl;
        //        cout << "EcartLQmoinsQ: " << endl;
        //        for (int i_aff=0; i_aff<Ens_EcartLQmoinsQ.size(); i_aff++)
        //                cout << "ens" << i_aff << "<-c(" << Ens_EcartLQmoinsQ[i_aff];
        //        cout << ")" << endl;
        cout << "coutdep0P sur k iterations diff: " << endl;
        for (int i=0; i<Ens_coutdep0[0].size(); i++) {
                cout << "test<-c(";
                for (int j=0; j<Ens_coutdep0.size(); j++) {
                        cout << Ens_coutdep0[j][i] << "," ;
                }
                cout << ")" << endl;
        }
        cout << "EcartLQmoinsQ " << endl;
        for (int i=0; i<Ens_EcartLQmoinsQ[0].size(); i++) {
                cout << "test<-c(";
                for (int j=0; j<Ens_EcartLQmoinsQ.size(); j++) {
                        cout << Ens_EcartLQmoinsQ[j][i] << "," ;
                }
                cout << ")" << endl;
        }
        
        // @TODO Probabilite
        vector<vector<double> > Ens_EcartPmoinsPstar,Ens_coutdep0P;
        vector<double> EcartPmoinsPstar,coutdep0P;
        for (int i=0; i<EnsSortieValueNrjParIterationProbabilite.size(); i++) {
                // Par job
                EcartPmoinsPstar.erase(EcartPmoinsPstar.begin(),EcartPmoinsPstar.end());
                coutdep0P.erase(coutdep0P.begin(),coutdep0P.end());
                for (int jobi=0; jobi<EnsSortieValueNrjParIterationProbabilite[i].size(); jobi++) {
                        EcartPmoinsPstar.push_back(EnsSortieValueNrjParIterationProbabilite[i][jobi][2]);
                        coutdep0P.push_back((Resultat_sortie[i][0]-EnsSortieValueNrjParIterationProbabilite[i][jobi][1])/EnsSortieValueNrjParIterationProbabilite[i][jobi][1]);// OA-Ql/Ql
                }
                Ens_EcartPmoinsPstar.push_back(EcartPmoinsPstar);
                Ens_coutdep0P.push_back(coutdep0P);
        }
        cout << "===== CAS PROBAILITE APPRENTISSAGE =====" << endl;
        //        cout << "coutdep0P sur k iterations diff: " << endl;
        //        for (int i_aff=0; i_aff<Ens_EcartPmoinsPstar.size(); i_aff++) {
        //                cout << "ens" << i_aff << "<-c(" << Ens_coutdep0P[i_aff];
        //        }
        //        cout << ")" << endl;
        //        cout << "EcartPmoinsPstar " << endl;
        //        for (int i_aff=0; i_aff<Ens_EcartPmoinsPstar.size(); i_aff++)
        //                cout << "ens" << i_aff << "<-c(" << Ens_EcartPmoinsPstar[i_aff];
        //        cout << ")" << endl;
        
        cout << "coutdep0P sur k iterations diff: " << endl;
        for (int i=0; i<Ens_coutdep0P[0].size(); i++) {
                cout << "test<-c(";
                for (int j=0; j<Ens_coutdep0P.size(); j++) {
                        cout << Ens_coutdep0P[j][i] << "," ;
                }
                cout << ")" << endl;
        }
        cout << "EcartPmoinsPstar " << endl;
        for (int i=0; i<Ens_EcartPmoinsPstar[0].size(); i++) {
                cout << "test<-c(";
                for (int j=0; j<Ens_EcartPmoinsPstar.size(); j++) {
                        cout << Ens_EcartPmoinsPstar[j][i] << "," ;
                }
                cout << ")" << endl;
        }
        
        cout << "================================================" << endl;
        cout << "ResOA " << ResOA << endl;
        cout << "ResQl " << ResQl << endl;
        cout << "ResVI " << ResVI << endl;
        cout << "ResMatriceProba " << ResMatriceProba << endl;
        cout << "================================================" << endl;
        cout << "PerteProbaM: " << PerteMatriceProbaVI;
        cout << "GainProbaMatricevsOA: " << PerteMatriceProbaQl;
        cout << "PerteQlvsVI: " << PerteQLvsVI;
        cout << "GainQLvsOA: " << GainQLvsOA;
        cout << "DiffSpec: " << DiffSpec;
        
        double sommePerteQLvsVI=0,sommeGainQLvsOA=0, sommeDiffSpec=0, sommePerteMatriceProbavsVI=0;
        double sommeEcartTypePerteQLvsVI=0,sommeEcartTypeGainQLvsOA=0,sommeEcartTypeDiffSpec=0;
        for (int i=0; i< PerteQLvsVI.size(); i++) {
                sommePerteMatriceProbavsVI+=PerteMatriceProbaVI[i];
                sommePerteQLvsVI+=PerteQLvsVI[i];
                sommeGainQLvsOA+=GainQLvsOA[i];
                sommeDiffSpec+=DiffSpec[i];
                sommeEcartTypePerteQLvsVI+=pow(PerteQLvsVI[i],2);
                sommeEcartTypeGainQLvsOA+=pow(GainQLvsOA[i],2);
                sommeEcartTypeDiffSpec+=pow(DiffSpec[i],2);
                SommeEcartAvecOptimalPct += EcartAvecOptimal[i][0];
                SommeEcartAvecOptimalValue += EcartAvecOptimal[i][1];
        }
        cout << "================================================" << endl;
        cout << "EcartAvecOptimal en % Moyen etat 0 :  " << SommeEcartAvecOptimalPct/(double)(GainQLvsOA.size()) << endl;
        cout << "EcartAvecOptimal en valeur Moyen   :  " << SommeEcartAvecOptimalValue/(double)(GainQLvsOA.size()) << endl;
        cout << "================================================" << endl;
        double meanPerteMatriceProbavsVI = (double)sommePerteMatriceProbavsVI/(double)(PerteMatriceProbaVI.size());
        cout << "======= DESAVANTAGE MatriceProba par rapport à l'optimal: Perte MatriceProba vs VI ======" << endl;
        cout << "PerteMatriceProba moyen: " << meanPerteMatriceProbavsVI << endl;
        
        double meanPerteQlvsVI = (double)sommePerteQLvsVI/(double)(PerteQLvsVI.size()), meanGainQLvsOA = (double)sommeGainQLvsOA/(double)(GainQLvsOA.size()), meanDiffSpec = (double)sommeDiffSpec/(double)(DiffSpec.size());
        cout << "======= DESAVANTAGE Ql par rapport à l'optimal: Perte Ql vs VI ======" << endl;
        cout << "PerteQlvsVI moyen: " << meanPerteQlvsVI << endl;
        // Ecart Type
        double ecart_typeTypePerteQLvsVI = sqrt(sommeEcartTypePerteQLvsVI/(double)(PerteQLvsVI.size()) - pow(meanPerteQlvsVI,2));
        cout << "ecart type " <<  ecart_typeTypePerteQLvsVI << endl;
        double intconfminPerteQLvsVI = meanPerteQlvsVI - 1.96*ecart_typeTypePerteQLvsVI/sqrt((int)(PerteQLvsVI.size()));
        double intconfmaxPerteQLvsVI = meanPerteQlvsVI + 1.96*ecart_typeTypePerteQLvsVI/sqrt((int)(PerteQLvsVI.size()));
        cout << "confidence interval 95% " << intconfminPerteQLvsVI << "    " << intconfmaxPerteQLvsVI << endl;
        
        cout << "======= AVANTAGE QL par rapport à OA: Gain Ql vs OA ======" << endl;
        cout << "GainQLvsOA moyen: " <<  meanGainQLvsOA << endl;
        double ecart_typeTypeGainQLvsOA = sqrt(sommeEcartTypeGainQLvsOA/(double)(GainQLvsOA.size()) - pow(meanGainQLvsOA,2));
        cout << "ecart type " <<  ecart_typeTypeGainQLvsOA << endl;
        double intconfminGainQLvsOA = meanGainQLvsOA - 1.96*ecart_typeTypeGainQLvsOA/sqrt((int)(GainQLvsOA.size()));
        double intconfmaxGainQLvsOA = meanGainQLvsOA + 1.96*ecart_typeTypeGainQLvsOA/sqrt((int)(GainQLvsOA.size()));
        cout << "confidence interval 95% " << intconfminGainQLvsOA << "    " << intconfmaxGainQLvsOA << endl;
        
        cout << "======= DIFF SPEC (SQL-OA)/(OA-VI) ======" << endl;
        cout << "GainQLvsOA moyen: " <<  meanDiffSpec << endl;
        double ecart_typeTypeDiffSpec = sqrt(sommeEcartTypeDiffSpec/(double)(DiffSpec.size()) - pow(meanDiffSpec,2));
        cout << "ecart type " <<  ecart_typeTypeGainQLvsOA << endl;
        double intconfminDiffSpec = meanDiffSpec - 1.96*ecart_typeTypeDiffSpec/sqrt((int)(DiffSpec.size()));
        double intconfmaxDiffSpec = meanDiffSpec + 1.96*ecart_typeTypeDiffSpec/sqrt((int)(DiffSpec.size()));
        cout << "confidence interval 95% " << intconfminDiffSpec << "    " << intconfmaxDiffSpec << endl;
        
        cout << endl;
        destruction_hashparam(M);
        return 0;
}

int RandomisatioMatrixJob(map<int, vector<Job> > & matrix_job,int & max_deadline, int & max_size, int & max_viewdeadline, int & maxViewSize) {
        Job job_test;
        vector<Job> ens_job, reste_ens_job;
        map<int,vector<Job> >::iterator it;
        
        matrix_job.erase(matrix_job.begin(), matrix_job.end());
        
        double somme = 0;
        
        int borneMinDeadline = 1;
        int borneMinSize = 1;
        
        // Aleatoire entre 1 et 3 jobs
        int max_jobsnb = 2;
        int nbre_jobs = (int)((rand()%(max_jobsnb-1+1))+1);
        int i=0;
        double arrivalrateProvi;
        
        while ((i<nbre_jobs || somme < 0.7) && somme < 0.8) {// && somme<0.94) {
                //                              for (int i=0; i<nbre_jobs; i++) {
                //@ADDD                cout << "| NEWJOBS |" << endl;
                job_test.period = 1;
                job_test.deadline = (int)((rand() % (max_deadline-borneMinDeadline+1)) + borneMinDeadline);
                job_test.taille = (int)((rand() % (max_size-borneMinSize+1)) + borneMinSize);
                arrivalrateProvi = (double)rand()/(double)RAND_MAX*(1-somme);
                // @DONE Rajout de la condition Arrival rate > 0.05
                while (arrivalrateProvi<0.1 || arrivalrateProvi>0.9 || 1-somme-arrivalrateProvi<0.1)
                        arrivalrateProvi = (double)rand()/(double)RAND_MAX*(1-somme);
                job_test.arrival_rate = arrivalrateProvi;
                somme += job_test.arrival_rate;
                matrix_job[0].push_back(job_test);
                cout <<"(" << job_test.taille << "," << job_test.deadline  << ")" << "=>" << job_test.arrival_rate << endl;
                max_deadline = max(max_deadline, job_test.deadline);
                max_viewdeadline = max(max_viewdeadline, job_test.deadline);
                max_size = max(max_size, job_test.taille);
                maxViewSize = max(maxViewSize, job_test.taille);
                i++;
                //break;
        }
        //        job_test.period = 1;
        //        job_test.deadline = 2;
        //        job_test.taille = 4;
        //        arrivalrateProvi = 0.62;
        //        // @DONE Rajout de la condition Arrival rate > 0.05
        //        while (arrivalrateProvi<0.1 || arrivalrateProvi>0.9 || 1-somme-arrivalrateProvi<0.1)
        //                arrivalrateProvi = (double)rand()/(double)RAND_MAX*(1-somme);
        //        job_test.arrival_rate = arrivalrateProvi;
        //        somme += job_test.arrival_rate;
        //        matrix_job[0].push_back(job_test);
        //        cout <<"(" << job_test.taille << "," << job_test.deadline  << ")" << "=>" << job_test.arrival_rate << endl;
        //        max_deadline = max(max_deadline, job_test.deadline);
        //        max_viewdeadline = max(max_viewdeadline, job_test.deadline);
        //        max_size = max(max_size, job_test.taille);
        //        maxViewSize = max(maxViewSize, job_test.taille);
        //        job_test.period = 1;
        //        job_test.deadline = 1;
        //        job_test.taille = 2;
        //        arrivalrateProvi = 0.26;
        //        // @DONE Rajout de la condition Arrival rate > 0.05
        //        while (arrivalrateProvi<0.1 || arrivalrateProvi>0.9 || 1-somme-arrivalrateProvi<0.1)
        //                arrivalrateProvi = (double)rand()/(double)RAND_MAX*(1-somme);
        //        job_test.arrival_rate = arrivalrateProvi;
        //        somme += job_test.arrival_rate;
        //        matrix_job[0].push_back(job_test);
        //        cout <<"(" << job_test.taille << "," << job_test.deadline  << ")" << "=>" << job_test.arrival_rate << endl;
        //        max_deadline = max(max_deadline, job_test.deadline);
        //        max_viewdeadline = max(max_viewdeadline, job_test.deadline);
        //        max_size = max(max_size, job_test.taille);
        //        maxViewSize = max(maxViewSize, job_test.taille);
        
        //        job_test.period = 1;
        //        job_test.deadline = 2;
        //        job_test.taille = 2;
        //        arrivalrateProvi = 0.61;
        //        // @DONE Rajout de la condition Arrival rate > 0.05
        //        while (arrivalrateProvi<0.1 || arrivalrateProvi>0.9 || 1-somme-arrivalrateProvi<0.1)
        //                arrivalrateProvi = (double)rand()/(double)RAND_MAX*(1-somme);
        //        job_test.arrival_rate = arrivalrateProvi;
        //        somme += job_test.arrival_rate;
        //        matrix_job[0].push_back(job_test);
        //        max_deadline = max(max_deadline, job_test.deadline);
        //        max_viewdeadline = max(max_viewdeadline, job_test.deadline);
        //        max_size = max(max_size, job_test.taille);
        //        maxViewSize = max(maxViewSize, job_test.taille);
        //        
        //        job_test.period = 1;
        //        job_test.deadline = 2;
        //        job_test.taille = 1;
        //        arrivalrateProvi = 0.16;
        //        // @DONE Rajout de la condition Arrival rate > 0.05
        //        while (arrivalrateProvi<0.1 || arrivalrateProvi>0.9 || 1-somme-arrivalrateProvi<0.1)
        //                arrivalrateProvi = (double)rand()/(double)RAND_MAX*(1-somme);
        //        job_test.arrival_rate = arrivalrateProvi;
        //        somme += job_test.arrival_rate;
        //        matrix_job[0].push_back(job_test);
        //        max_deadline = max(max_deadline, job_test.deadline);
        //        max_viewdeadline = max(max_viewdeadline, job_test.deadline);
        //        max_size = max(max_size, job_test.taille);
        //        maxViewSize = max(maxViewSize, job_test.taille);
        
        
        //        // TOADD
        //        job_test.period = 1;
        //        job_test.deadline = 2;
        //        (int)((rand() % (max_deadline-borneMinDeadline+1)) + borneMinDeadline);
        //        job_test.taille = 1;//1
        //        (int)((rand() % (max_size-borneMinSize+1)) + borneMinSize);
        //        arrivalrateProvi = 0.724;
        //        (double)rand()/(double)RAND_MAX*(1-somme);
        //        // @DONE Rajout de la condition Arrival rate > 0.05
        //        while (arrivalrateProvi<0.05)
        //                arrivalrateProvi = (double)rand()/(double)RAND_MAX*(1-somme);
        //        job_test.arrival_rate = arrivalrateProvi;
        //        somme += job_test.arrival_rate;
        //        matrix_job[0].push_back(job_test);
        //        cout <<"(" << job_test.taille << "," << job_test.deadline  << ")" << "=>" << job_test.arrival_rate << endl;
        //        max_deadline = max(max_deadline, job_test.deadline);
        //        max_viewdeadline = max(max_viewdeadline, job_test.deadline);
        //        max_size = max(max_size, job_test.taille);
        //        i++;
        //        job_test.period = 1;
        //        job_test.deadline = 2;
        //        (int)((rand() % (max_deadline-borneMinDeadline+1)) + borneMinDeadline);
        //        job_test.taille = 3;
        //        (int)((rand() % (max_size-borneMinSize+1)) + borneMinSize);
        //        arrivalrateProvi = 0.06;
        //        (double)rand()/(double)RAND_MAX*(1-somme);
        //        // @DONE Rajout de la condition Arrival rate > 0.05
        //        while (arrivalrateProvi<0.05)
        //                arrivalrateProvi = (double)rand()/(double)RAND_MAX*(1-somme);
        //        job_test.arrival_rate = arrivalrateProvi;
        //        somme += job_test.arrival_rate;
        //        matrix_job[0].push_back(job_test);
        //        cout <<"(" << job_test.taille << "," << job_test.deadline  << ")" << "=>" << job_test.arrival_rate << endl;
        //        max_deadline = max(max_deadline, job_test.deadline);
        //        max_viewdeadline = max(max_viewdeadline, job_test.deadline);
        //        max_size = max(max_size, job_test.taille);
        //        
        //        
        //        job_test.period = 1;
        //        job_test.deadline = 2;
        //        (int)((rand() % (max_deadline-borneMinDeadline+1)) + borneMinDeadline);
        //        job_test.taille = 4;
        //        (int)((rand() % (max_size-borneMinSize+1)) + borneMinSize);
        //        arrivalrateProvi = 0.2037;
        //        (double)rand()/(double)RAND_MAX*(1-somme);
        //        // @DONE Rajout de la condition Arrival rate > 0.05
        //        while (arrivalrateProvi<0.05)
        //                arrivalrateProvi = (double)rand()/(double)RAND_MAX*(1-somme);
        //        job_test.arrival_rate = arrivalrateProvi;
        //        somme += job_test.arrival_rate;
        //        matrix_job[0].push_back(job_test);
        //        cout <<"(" << job_test.taille << "," << job_test.deadline  << ")" << "=>" << job_test.arrival_rate << endl;
        //        max_deadline = max(max_deadline, job_test.deadline);
        //        max_viewdeadline = max(max_viewdeadline, job_test.deadline);
        //        max_size = max(max_size, job_test.taille);
        
        //        cout << "| NEWJOBS |" << endl;
        //        job_test.period = 1;
        //        job_test.deadline = 2;
        //        (int)((rand() % (max_deadline-borneMinDeadline+1)) + borneMinDeadline);
        //        job_test.taille = 4;
        //        (int)((rand() % (max_size-borneMinSize+1)) + borneMinSize);
        //        job_test.arrival_rate = 0.106;
        //        (double)rand()/(double)RAND_MAX*(1-somme);
        //        somme += job_test.arrival_rate;
        //        matrix_job[0].push_back(job_test);
        //        cout <<"(" << job_test.taille << "," << job_test.deadline  << ")" << "=>" << job_test.arrival_rate << endl;
        //        max_deadline = max(max_deadline, job_test.deadline);
        //        max_size = max(max_size, job_test.taille);
        
        /****/
        
        //        for (int i=0; i<(int)(*offset).size();i++) {
        //                job_test.period=(*period)[i];
        //                job_test.taille=(*size)[i];
        //                job_test.deadline=(*deadline)[i];
        //                job_test.arrival_rate=(*arrival_rate)[i];
        //                job_test.execution_time_rate = 0.7;
        //                
        //                it = matrix_job.find((*offset)[i]);
        //                if (it!=matrix_job.end()) {
        //                        reste_ens_job = matrix_job[(*offset)[i]];
        //                        reste_ens_job.push_back(job_test);
        //                        matrix_job[(*offset)[i]] = reste_ens_job;
        //                } else {
        //                        ens_job.push_back(job_test);
        //                        matrix_job[(*offset)[i]] = ens_job;
        //                }
        //                reste_ens_job.clear();
        //                ens_job.clear();
        //                if (!(reste_ens_job.empty() && ens_job.empty())) {
        //                        return 1;
        //                }
        //        }
        
        return 0;
}

// A partir de x,s,y on détermine LE job arrivé (c,d) = y-x+s
vector<int> Recuperation_Jobs(vector<int> & etat_prec, int vitesse,vector<int> & etat_suiv) {
        //        cout << "===> " << etat_prec;
        //        cout << vitesse << endl;
        //        cout << etat_suiv;
        
        vector<int> Job;
        int taille=0,deadline=0; // par défaut Arrivé job (0,0)
        vector<int> X,Y;
        X = etat_prec;
        // Fais comme si (0,0) est arrivé et regarde la différence
        Changement_Etat_Espace_Compact(X,Y,vitesse,0,0);
        // etat_suiv - X == (ci,di)
        // cas job arrivée apporte une nvelle deadline
        if (etat_suiv.size() !=  Y.size()) {
                int i=0;
                while (i<(int)(etat_suiv.size())-2) {
                        if (etat_suiv[i] != Y[i] && etat_suiv[i] != Y[i]) {
                                taille = etat_suiv[i]; deadline = etat_suiv[i+1];
                        } else {
                                i++;
                        }
                }
                if (i==(int)(etat_suiv.size())-2) {
                        taille = etat_suiv[i]; deadline = etat_suiv[i+1];
                }
        } else {
                // cas job arrivée se cumule avec une deadline existante
                for (int i=0; i<etat_suiv.size(); i++) {
                        if (etat_suiv[i] != Y[i]) {
                                taille = etat_suiv[i] - Y[i];
                                deadline = etat_suiv[i+1];
                                break;
                        } else {
                                i++;
                        }
                }
        }
        Job.push_back(taille); Job.push_back(deadline);
        //        cout << Job << endl;
        //        cout << "============" << endl;
        return Job;
}

bool Difference_MatriceProba(unordered_map<size_t,double> & Value_MatriceProba_TableHachageValue,unordered_map<size_t,double> & Value_MatriceProba_TableHachageValuePREC, double epsilon,unordered_map<size_t,vector<int> > & Etat_Table_Hachage,unordered_map<size_t,vector<size_t> > & Index_MatriceProba_TableHachageIndex,map<int, vector<Job> > & matrix_job, unordered_map<size_t,vector<int> > & Vitesses_TableHachage_Proba, unordered_map<size_t,double> & NombrePassage_MatriceProba_TableHachage) {
        //        if (Value_MatriceProba_TableHachageValue.size() != Value_MatriceProba_TableHachageValuePREC.size()) {
        //                return true;
        //        } else {
        for (unordered_map<size_t,double>::iterator it = Value_MatriceProba_TableHachageValue.begin(); it != Value_MatriceProba_TableHachageValue.end(); it++) {
                vector<size_t> xVitessey = Index_MatriceProba_TableHachageIndex[it->first];
                // @TODO Add 
                //                if (NombrePassage_MatriceProba_TableHachage[it->first]>100000) {
                //                        cout << "sup 100000 " << endl;
                //                }
                //                if (1/(double)sqrt(NombrePassage_MatriceProba_TableHachage[it->first]) > epsilon) {
                //                        return true;
                //                }
                // @DONE cas ou l'on compare par job arrivé
                vector<int> Job_arrive = Recuperation_Jobs(Etat_Table_Hachage[xVitessey[0]],(int)xVitessey[1],Etat_Table_Hachage[xVitessey[2]]);
                // Recherche du job dans matrix_job[0] car on ne considere que les offset=0
                // @TODO tester les case de multi-job arrivee
                for (vector<Job>::iterator it_matrixJob = matrix_job[0].begin(); it_matrixJob != matrix_job[0].end(); it_matrixJob++) {
                        if ((*it_matrixJob).taille == Job_arrive[0] && (*it_matrixJob).deadline == Job_arrive[1]) {
                                if (abs((*it_matrixJob).arrival_rate - it->second) > epsilon) {
                                        //                                        cout << (*it_matrixJob).arrival_rate << " , " << it->second << endl;
                                        return true;
                                }
                        }
                        
                }
                
                //                        vector<int> suiv; suiv.push_back(2); suiv.push_back(1);
                //                        size_t hash_suiv = boost::hash_value(suiv);
                //                        if (hash_suiv == test[2]) {
                //                                if (abs(it->second - 0.7) > epsilon)
                //                                        return true;
                //                        } else {
                //                                if (abs(it->second - 0.3) > epsilon)
                //                                        return true;
                //                        }
                
                //                        cout << abs(it->second - Value_MatriceProba_TableHachageValuePREC[it->first]) << endl;
                //                        if (abs(it->second - Value_MatriceProba_TableHachageValuePREC[it->first]) > epsilon)
                //                                return true;
        }
        //        }
        return false;
}

double CalculConvergenceMatriceProba(unordered_map<size_t,double> & Value_MatriceProba_TableHachageValue,unordered_map<size_t,double> & Value_MatriceProba_TableHachageValuePREC, double epsilon,unordered_map<size_t,vector<int> > & Etat_Table_Hachage,unordered_map<size_t,vector<size_t> > & Index_MatriceProba_TableHachageIndex,map<int, vector<Job> > & matrix_job, unordered_map<size_t,vector<int> > & Vitesses_TableHachage_Proba, unordered_map<size_t,double> & NombrePassage_MatriceProba_TableHachage) {
        double spanMaxmoinsMin;
        double minValue = INT_MAX;
        double maxValue = INT_MIN;
        for (unordered_map<size_t,double>::iterator it = Value_MatriceProba_TableHachageValue.begin(); it != Value_MatriceProba_TableHachageValue.end(); it++) {
                vector<size_t> xVitessey = Index_MatriceProba_TableHachageIndex[it->first];
                // @DONE cas ou l'on compare par job arrivé
                vector<int> Job_arrive = Recuperation_Jobs(Etat_Table_Hachage[xVitessey[0]],(int)xVitessey[1],Etat_Table_Hachage[xVitessey[2]]);
                // Recherche du job dans matrix_job[0] car on ne considere que les offset=0
                // @TODO tester les case de multi-job arrivee
                double value = 0;
                for (vector<Job>::iterator it_matrixJob = matrix_job[0].begin(); it_matrixJob != matrix_job[0].end(); it_matrixJob++) {
                        if ((*it_matrixJob).taille == Job_arrive[0] && (*it_matrixJob).deadline == Job_arrive[1])
                                value += fabs((*it_matrixJob).arrival_rate - it->second);
                }
                minValue = min(minValue,value);
                maxValue = max(maxValue,value);
        }
        cout << maxValue - minValue << endl;
        spanMaxmoinsMin = maxValue - minValue;
        return spanMaxmoinsMin;
}



bool comparaison_boucle_ProbaMatrix(unordered_map<size_t, double> & Energie_MatrixProba, unordered_map<size_t, double> & Energie_MatrixProbaPREC,double epsilonProba_VI) {
        for (unordered_map<size_t, double>::iterator it_compare = Energie_MatrixProba.begin(); it_compare != Energie_MatrixProba.end(); it_compare++) {
                //                cout << abs(it_compare->second - Energie_MatrixProbaPREC[it_compare->first]) << endl;
                //                cout << it_compare->second << "  " << Energie_MatrixProbaPREC[it_compare->first] << endl;
                if (abs(it_compare->second - Energie_MatrixProbaPREC[it_compare->first]) > epsilonProba_VI)
                        return false;
        }
        return true;
}
int CalculTauxConvergencePMatrix(double discount_factor,mt19937 generator,uniform_real_distribution<double> dis, int max_period, int max_size, int max_deadline, int max_speeds, map<int,vector<Job> > & matrix_job,vector<vector<double> > & espace_detat_init, vector<vector<int> > & EspaceEtat_MatrixProba,unordered_map<size_t,vector<int> > & Etat_TableHachage_Proba,unordered_map<size_t,vector<int> > & Vitesses_TableHachage_Proba, vector<int> & VitesseGen_MatrixProb,unordered_map<size_t,double> & Value_MatriceProba_TableHachageValue,double epsilon_Proba, double epsilonProba_VI,vector<vector<double> > & SortieValueNrjParIteration) {
        unordered_map<size_t, double> Energie_MatrixProba,Energie_MatrixProbaPREC;
        unordered_map<size_t, int> Vitesse_MatrixProba;
        vector<vector<int> > espace_detat_initInt;
        vector<int> etatBis;
        vector<int> VitessesChoisiesOA;
        for (int i=0; i<espace_detat_init.size(); i++) {
                etatBis.erase(etatBis.begin(), etatBis.end());
                for (int j=0; j<espace_detat_init[i].size(); j++) {
                        etatBis.push_back(espace_detat_init[i][j]);
                }
                espace_detat_initInt.push_back(etatBis);
        }
        // Init
        for (unordered_map<size_t, vector<int> >::iterator it_init = Etat_TableHachage_Proba.begin(); it_init != Etat_TableHachage_Proba.end(); it_init++) {
                Energie_MatrixProba[it_init->first] = 0;
                Vitesse_MatrixProba[it_init->first] = 0;
                Energie_MatrixProbaPREC[it_init->first]= 1;
        }
        
        int iter_Proba = 0;
        while (true) {
                iter_Proba++;
                if (comparaison_boucle_ProbaMatrix(Energie_MatrixProba,Energie_MatrixProbaPREC,epsilonProba_VI))
                        break;
                Energie_MatrixProbaPREC = Energie_MatrixProba;
                iter_Proba++;
                vector<int> etatx,etaty; int vitesseProba; double probaxVitessey;
                for (unordered_map<size_t, vector<int> >::iterator it_etatx = Etat_TableHachage_Proba.begin(); it_etatx != Etat_TableHachage_Proba.end(); it_etatx++) {
                        etatx = it_etatx->second;
                        vector<double> EnergieChoixVitesse;
                        for (vector<int>::iterator it_vitesse = Vitesses_TableHachage_Proba[it_etatx->first].begin(); it_vitesse != Vitesses_TableHachage_Proba[it_etatx->first].end(); it_vitesse++) {
                                vitesseProba = *it_vitesse;
                                double Energie = cout_nrj(vitesseProba,max_speeds);
                                for (unordered_map<size_t, vector<int> >::iterator it_etaty = Etat_TableHachage_Proba.begin(); it_etaty != Etat_TableHachage_Proba.end(); it_etaty++) {
                                        vector<size_t> EtatProba;
                                        etaty = it_etaty->second;
                                        EtatProba.push_back(it_etatx->first); EtatProba.push_back((size_t)vitesseProba); EtatProba.push_back(it_etaty->first);
                                        size_t hash_proba_etat;
                                        vector<int> testT2_VI;
                                        testT2_VI.insert(testT2_VI.end(), etatx.begin(),etatx.end());
                                        testT2_VI.insert(testT2_VI.end(), vitesseProba);
                                        testT2_VI.insert(testT2_VI.end(), etaty.begin(),etaty.end());
                                        hash_proba_etat = boost::hash_value(testT2_VI);
                                        std::unordered_map<size_t,double>::const_iterator trouver = Value_MatriceProba_TableHachageValue.find(hash_proba_etat);
                                        if (trouver != Value_MatriceProba_TableHachageValue.end()) {
                                                probaxVitessey = Value_MatriceProba_TableHachageValue[hash_proba_etat];
                                        } else {
                                                probaxVitessey = 0;
                                        }
                                        Energie += discount_factor * probaxVitessey*Energie_MatrixProbaPREC[it_etaty->first];
                                }
                                EnergieChoixVitesse.push_back(Energie);
                        }
                        vector<double>::iterator it_pos = min_element(EnergieChoixVitesse.begin(),EnergieChoixVitesse.end());
                        int dist = (int)distance(EnergieChoixVitesse.begin(), it_pos);
                        Energie_MatrixProba[it_etatx->first] = EnergieChoixVitesse[dist];
                        Vitesse_MatrixProba[it_etatx->first] = Vitesses_TableHachage_Proba[it_etatx->first][dist];
                }
        }
        // Attention on doit passer de l'espace reduit à l'espace general
        vector<int> etat_MatrixProba(max_deadline,0); int vitesse_MatrixProba = 0;
        VitesseGen_MatrixProb.erase(VitesseGen_MatrixProb.begin(),VitesseGen_MatrixProb.end());
        EspaceEtat_MatrixProba.erase(EspaceEtat_MatrixProba.begin(),EspaceEtat_MatrixProba.end());
        for (std::unordered_map<size_t,vector<int> >::const_iterator itetat = Etat_TableHachage_Proba.begin(); itetat != Etat_TableHachage_Proba.end(); itetat++) {
                for (int i=0; i < max_deadline; i++)
                        etat_MatrixProba[i]=0;
                for (int i=0; i<itetat->second.size(); i++) {
                        for (int kl=1; kl<=max_deadline; kl++) {
                                if (itetat->second[i+1]==kl)
                                        for (int ij=kl-1; ij<max_deadline; ij++)
                                                etat_MatrixProba[ij]+=itetat->second[i];
                        }
                        i++;
                }
                EspaceEtat_MatrixProba.push_back(etat_MatrixProba);
                vitesse_MatrixProba = Vitesse_MatrixProba[itetat->first];
                VitesseGen_MatrixProb.push_back(vitesse_MatrixProba);
        }
        // Calcul des positions des etats de VI, qui on été parcourus dans le learning.
        vector<int> PosEtat_MatrixProba;
        for (int i=0; i<EspaceEtat_MatrixProba.size(); i++) {
                vector<vector<int> >::iterator it = find(espace_detat_initInt.begin(), espace_detat_initInt.end(), EspaceEtat_MatrixProba[i]);
                if (it!=EspaceEtat_MatrixProba.end()) {
                        int indice_sortie = (int)(distance(espace_detat_initInt.begin(),it));
                        PosEtat_MatrixProba.push_back(indice_sortie);
                }
        }
        vector<double> PctEtatVisit;
        vector<double> cas_MatrixProba;
        vector<double> EnergieOAQl2Ql3VI,Etat1_EnergieOAQl2Ql3VI;
        vector<double> nrjOA,nrjQl2,nrjQl3,nrjVI;
        vector<double> Energie_Etat1_PAppriseQl;
        
        vector<vector<int> > EspaceEtatTEST = EspaceEtat_MatrixProba;
        vector<int> VitesseGen = VitesseGen_MatrixProb;
        PctEtatVisit = Pct_Etat_visiter(3,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, EspaceEtatTEST,  max_deadline,  PosEtat_MatrixProba);
        bool VI=false; vector<double> EnergieOrdonnerProv_Specifique;
        cas_MatrixProba = CalculEnergieParEtat(3,discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, EspaceEtatTEST,  max_deadline,  PosEtat_MatrixProba,EspaceEtatTEST,PctEtatVisit,VI,EnergieOrdonnerProv_Specifique);
        cout << "CAS MATRIX APPRENTISSAGE PROBA, cout en letat (0,0): " << cas_MatrixProba[1] << endl;
        Energie_Etat1_PAppriseQl.push_back(cas_MatrixProba[0]);Energie_Etat1_PAppriseQl.push_back(cas_MatrixProba[1]);
        SortieValueNrjParIteration.push_back(Energie_Etat1_PAppriseQl);
        return 0;
}

int Apprentissage_Matrice_proba(int nb_simu_apprentissage,vector<vector<double> > & espace_detat_initInt,vector<vector<double> > & Energie_Etat1_PAppriseQl,double discount_factor,mt19937 generator,uniform_real_distribution<double> dis, int max_period, int max_size, int max_deadline, int max_speeds, map<int,vector<Job> > & matrix_job,  vector<vector<int> > & EspaceEtat_MatrixProba, vector<int> & VitesseGen_MatrixProb, double epsilon_Proba, double epsilonProba_VI) {
        /** EN COURS (PQL), cas trois vitesse avec vOA-1, vOA et vOA+1 **/
        /**** @TODO Apprentissage de la matrice P(x,s,y) avant de calculer la politique optimale et donc le cout ****/
        unordered_map<size_t,vector<int> > Etat_TableHachage_Proba;
        unordered_map<size_t,vector<int> > Vitesses_TableHachage_Proba;
        // Matrice Proba index et value
        unordered_map<size_t,vector<size_t> > Index_MatriceProba_TableHachageIndex; // size_t de x, y et s
        unordered_map<size_t,double> Value_MatriceProba_TableHachageValue, Value_MatriceProba_TableHachageValuePREC;
        unordered_map<size_t,double> NombrePassage_MatriceProba_TableHachage,PremierPassage_MatriceProba_TableHachage;
        
        vector<int> etat_courant(2,0); vector<int> vitessesP(1,0);
        // Choix sur le type de clé, et Init pour 0
        size_t hash_etat_courant = boost::hash_value(etat_courant), hash_etat_suivant, hash_proba_etat;
        Etat_TableHachage_Proba[hash_etat_courant] = etat_courant;
        Vitesses_TableHachage_Proba[hash_etat_courant] = vitessesP;
        
        size_t hash_proba_etat0 = 0;
        //        boost::hash_combine(hash_proba_etat0, etat_courant);
        //        boost::hash_combine(hash_proba_etat0, 0);
        //        boost::hash_combine(hash_proba_etat0, etat_courant);
        vector<int> testT2;
        testT2.insert(testT2.end(), etat_courant.begin(),etat_courant.end());
        testT2.insert(testT2.end(), 0);
        testT2.insert(testT2.end(), etat_courant.begin(),etat_courant.end());
        hash_proba_etat = boost::hash_value(testT2);
        
        vector<size_t> Proba_etat0; Proba_etat0.push_back(hash_etat_courant); Proba_etat0.push_back((size_t)0); Proba_etat0.push_back(hash_etat_courant);
        //        size_t hash_proba_etat0 = boost::hash_value(Proba_etat0);
        Index_MatriceProba_TableHachageIndex[hash_proba_etat0] = Proba_etat0;
        Value_MatriceProba_TableHachageValue[hash_proba_etat0] = 0;
        Value_MatriceProba_TableHachageValuePREC[hash_proba_etat0] = 0;
        NombrePassage_MatriceProba_TableHachage[hash_proba_etat0] = 1;
        PremierPassage_MatriceProba_TableHachage [hash_proba_etat0] = 0;
        
        double sommeArrival = 0;
        for (int i=0; i<matrix_job[0].size(); i++)
                sommeArrival += matrix_job[0][i].arrival_rate;
        
        map<int, vector<Job> > matrix_jobBis = matrix_job;
        // CAs ou un job peut être nul
        if (1-sommeArrival>0) {
                Job NewJob;
                NewJob.arrival_rate = 1-sommeArrival;
                NewJob.taille=0; NewJob.deadline=0;
                matrix_jobBis[0].push_back(NewJob);
        }
        
        int i_verif=0;
        while (i_verif < nb_simu_apprentissage) {
                //                if (i_verif > 1000 && !Difference_MatriceProba(Value_MatriceProba_TableHachageValue,Value_MatriceProba_TableHachageValuePREC, epsilon_Proba, Etat_TableHachage_Proba,Index_MatriceProba_TableHachageIndex, matrix_jobBis,Vitesses_TableHachage_Proba,NombrePassage_MatriceProba_TableHachage))
                //                        break;
                // @TODO Cas general
                
                /*** @TODO TO ADD ***/
                if ((i_verif==100 || i_verif==200 || i_verif==300 || i_verif==400 || i_verif==500 || i_verif==600|| i_verif==700 || i_verif==800 || i_verif==900)) {
                        //if ((i_verif==1000 || i_verif==10000 || i_verif==100000 || i_verif==1000000 || i_verif==5000000 || i_verif==10000000)) {
                        //TODO CalculTauxConvergence
                        cout << "test==> " << i_verif << endl;
                        CalculTauxConvergencePMatrix(discount_factor, generator, dis, max_period, max_size, max_deadline, max_speeds,matrix_job,espace_detat_initInt,EspaceEtat_MatrixProba,Etat_TableHachage_Proba,Vitesses_TableHachage_Proba,VitesseGen_MatrixProb,Value_MatriceProba_TableHachageValue,epsilon_Proba,epsilonProba_VI,Energie_Etat1_PAppriseQl);
                        double spanmaxmin = CalculConvergenceMatriceProba(Value_MatriceProba_TableHachageValue,Value_MatriceProba_TableHachageValuePREC,epsilon_Proba,Etat_TableHachage_Proba,Index_MatriceProba_TableHachageIndex,matrix_job,Vitesses_TableHachage_Proba,NombrePassage_MatriceProba_TableHachage);
                        Energie_Etat1_PAppriseQl[(int)(Energie_Etat1_PAppriseQl.size())-1].push_back(spanmaxmin);
                }
                
                Value_MatriceProba_TableHachageValuePREC = Value_MatriceProba_TableHachageValue;
                
                /** Création du job arrivée    **/
                vector<vector<int> > job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
                int ct=job_arrive[0][0], dt=job_arrive[1][0]; //deadline_res.push_back(dt);taille_res.push_back(ct);
                //                        cout << "(" << ct << "," << dt << ")" << endl;
                for (std::unordered_map<size_t, vector<int> >::iterator itEtatx = Etat_TableHachage_Proba.begin(); itEtatx != Etat_TableHachage_Proba.end(); itEtatx++) {
                        etat_courant = itEtatx->second;
                        //                                cout << etat_courant << endl;
                        hash_etat_courant = boost::hash_value(etat_courant);
                        for (int ispeed=0;ispeed<Vitesses_TableHachage_Proba[itEtatx->first].size(); ispeed++) {
                                vector<int> etat_suivant; vector<int> res = etat_courant;
                                Changement_Etat_Espace_Compact(etat_courant,etat_suivant,Vitesses_TableHachage_Proba[itEtatx->first][ispeed],ct,dt); // Calcul etat suivant reel
                                //                                        cout << etat_suivant << endl;
                                //                                        cout << Vitesses_TableHachage_Proba[itEtatx->first][ispeed] << endl;
                                hash_etat_suivant = boost::hash_value(etat_suivant);
                                // Séparation des cas y existe dans lespace detat ou pas.
                                vector<size_t> Proba_etat; Proba_etat.push_back(hash_etat_courant); Proba_etat.push_back((size_t)Vitesses_TableHachage_Proba[itEtatx->first][ispeed]); Proba_etat.push_back(hash_etat_suivant);
                                //hash_proba_etat = boost::hash_value(Proba_etat);
                                
                                size_t hash_proba_etat;
                                //                                boost::hash_combine(hash_proba_etat, etat_courant);
                                //                                boost::hash_combine(hash_proba_etat, Vitesses_TableHachage_Proba[itEtatx->first][ispeed]);
                                //                                boost::hash_combine(hash_proba_etat, etat_suivant);
                                vector<int> testT2_Appr;
                                testT2_Appr.insert(testT2_Appr.end(), etat_courant.begin(),etat_courant.end());
                                testT2_Appr.insert(testT2_Appr.end(), Vitesses_TableHachage_Proba[itEtatx->first][ispeed]);
                                testT2_Appr.insert(testT2_Appr.end(), etat_suivant.begin(),etat_suivant.end());
                                hash_proba_etat = boost::hash_value(testT2_Appr);
                                
                                unordered_map<size_t,vector<size_t> >::const_iterator it_cherche = Index_MatriceProba_TableHachageIndex.find(hash_proba_etat);
                                if (it_cherche != Index_MatriceProba_TableHachageIndex.end()) { // cas y existe déjà dans lespace detat
                                        for (std::unordered_map<size_t, vector<int> >::iterator it = Etat_TableHachage_Proba.begin(); it != Etat_TableHachage_Proba.end(); it++) {
                                                if (etat_suivant == it->second) { //(x,s,y) existe
                                                        Value_MatriceProba_TableHachageValue[hash_proba_etat] = (double)NombrePassage_MatriceProba_TableHachage[hash_proba_etat]/(double)(i_verif+1- PremierPassage_MatriceProba_TableHachage[hash_proba_etat]);//((double)NombrePassage_MatriceProba_TableHachage[hash_proba_etat]+1)*Value_MatriceProba_TableHachageValuePREC[hash_proba_etat] + (double)1/(double)(NombrePassage_MatriceProba_TableHachage[hash_proba_etat]+1); // cas (x,s,y) visité
                                                } else {
                                                        Value_MatriceProba_TableHachageValue[hash_proba_etat] = (double)NombrePassage_MatriceProba_TableHachage[hash_proba_etat]/(double)(i_verif+1- PremierPassage_MatriceProba_TableHachage[hash_proba_etat]);//((double)NombrePassage_MatriceProba_TableHachage[hash_proba_etat]+1)*Value_MatriceProba_TableHachageValuePREC[hash_proba_etat]; // cas (x,s,y) non visité
                                                }
                                        }
                                        NombrePassage_MatriceProba_TableHachage[hash_proba_etat]++;
                                } else { // cas y nexiste pas dans lespace detat => Initialisation des nouveaux etats
                                        Etat_TableHachage_Proba[hash_etat_suivant] = etat_suivant;
                                        // Initialisation vitesse
                                        vector<int> Vitesses_int;
                                        double vitesse_OA = calcul_OA_espace_compact(etat_suivant);
                                        double max_w = 0;
                                        for (int max_wk=0; max_wk<etat_suivant.size(); max_wk++) {
                                                max_w += etat_suivant[max_wk];
                                                max_wk++;
                                        }
                                        double firstStep = 0;
                                        for (int max_wk=0; max_wk<etat_suivant.size(); max_wk++) {
                                                if(etat_suivant[max_wk+1]==1)
                                                        firstStep += etat_suivant[max_wk];
                                                max_wk++;
                                        }
                                        if (vitesse_OA-1 >= 0 && vitesse_OA-1 >= firstStep)
                                                Vitesses_int.push_back(vitesse_OA-1);
                                        Vitesses_int.push_back(vitesse_OA);
                                        
                                        if (vitesse_OA+1 <= max_w)
                                                Vitesses_int.push_back(vitesse_OA+1);
                                        Vitesses_TableHachage_Proba[hash_etat_suivant] = Vitesses_int;
                                        
                                        // Initialisation de la matrice de Proba
                                        Index_MatriceProba_TableHachageIndex[hash_proba_etat] = Proba_etat;
                                        Value_MatriceProba_TableHachageValue[hash_proba_etat] = 0;
                                        NombrePassage_MatriceProba_TableHachage[hash_proba_etat] = 1;
                                        PremierPassage_MatriceProba_TableHachage[hash_proba_etat] = i_verif;
                                }
                        }
                }
                i_verif++;
        }
        //        cout << "========== MATRICE PROBA ============" << endl;
        //        for (unordered_map<size_t,double>::const_iterator it_testT = Value_MatriceProba_TableHachageValue.begin(); it_testT != Value_MatriceProba_TableHachageValue.end(); it_testT++) {
        //                cout << "==> " << it_testT->first << endl;
        //                vector<size_t> test = Index_MatriceProba_TableHachageIndex[it_testT->first];
        //                cout << Index_MatriceProba_TableHachageIndex[it_testT->first] << endl;
        //                cout << test[0] << endl;;
        //                cout << Etat_TableHachage_Proba[test[0]];
        //                cout << test[1] << endl;
        //                cout << Etat_TableHachage_Proba[test[2]];
        //                cout << "proba " << it_testT->second <<  " vs PREC " << Value_MatriceProba_TableHachageValuePREC[it_testT->first] << endl;
        //                vector<int> testJobArrivee = Recuperation_Jobs(Etat_TableHachage_Proba[test[0]], (int)test[1], Etat_TableHachage_Proba[test[2]]);
        //                cout << "jobarrivee: "  << testJobArrivee;
        //                cout << "------------" << endl;
        //        }
        //        cout << endl;
        //        cout << "===========" << endl;
        
        cout << "Matrice convergence en " <<  i_verif << " itérations  pour " << epsilon_Proba << endl;
        nbreIterationMatriceProba.push_back(i_verif);
        
        // @TODO Reconstruction de la matrice de proba pour appliquer VI ou introduction directement dans VI avec la definition ci-dessous 
        //                // Matrice Proba index et value
        //                unordered_map<size_t,vector<size_t> > Index_MatriceProba_TableHachageIndex; // size_t de x, y et s
        //                unordered_map<size_t,double> Value_MatriceProba_TableHachageValue;
        //                unordered_map<size_t,double> NombrePassage_MatriceProba_TableHachage,PremierPassage_MatriceProba_TableHachage;
        // @TODO remplacer matrix_job par Value_MatriceProba_TableHachageValue
        //                unordered_map<size_t,vector<int> > Etat_TableHachage_Proba;
        //                unordered_map<size_t,vector<int> > Vitesses_TableHachage_Proba;
        // @TODO remplacer espace_detat_init par Etat_TableHachage_Proba
        // @TODO table de hachage energie par etat et vitesse ==> resultat de VI
        unordered_map<size_t, double> Energie_MatrixProba,Energie_MatrixProbaPREC;
        unordered_map<size_t, int> Vitesse_MatrixProba;
        // Init
        for (unordered_map<size_t, vector<int> >::iterator it_init = Etat_TableHachage_Proba.begin(); it_init != Etat_TableHachage_Proba.end(); it_init++) {
                Energie_MatrixProba[it_init->first] = 0;
                Vitesse_MatrixProba[it_init->first] = 0;
                Energie_MatrixProbaPREC[it_init->first]= 1;
        }
        
        //        vector<int> etat1;etat1.push_back(2);etat1.push_back(2);
        //        vector<int> etat2;etat2.push_back(1);etat2.push_back(2);
        //        int vitesse1=1, vitesse2=2;
        //        vector<int> Ettat1,Ettat2;
        //        Ettat1.insert(Ettat1.end(),etat1.begin(),etat1.end());
        //        Ettat1.push_back(vitesse1);
        //        Ettat1.insert(Ettat1.end(),etat2.begin(),etat2.end());
        //        Ettat2.insert(Ettat2.end(),etat1.begin(),etat1.end());
        //        Ettat2.push_back(vitesse2);
        //        Ettat2.insert(Ettat2.end(),etat1.begin(),etat1.end());
        //        cout << Ettat1 << endl;
        //        cout << Ettat2 << endl;
        //        cout << boost::hash_value(Ettat1) << endl;
        //        cout << boost::hash_value(Ettat2) << endl;
        //        cout << boost::hash_value((int)boost::hash_value(etat1)) << endl;
        //        
        //        vector<size_t> test; test.push_back(boost::hash_value(etat1));
        //        test.push_back((size_t)vitesse1);
        //        test.push_back(boost::hash_value(etat2));
        //        vector<size_t> test2; test2.push_back(boost::hash_value(etat1));
        //        test2.push_back((size_t)vitesse2);
        //        test2.push_back(boost::hash_value(etat1));
        //        
        //        vector<int> etat1;etat1.push_back(2);etat1.push_back(2);
        //        vector<int> etat2;etat2.push_back(1);etat2.push_back(2);
        //        int vitesse1=1, vitesse2=2;
        //        std::unordered_map<size_t, double> testGen;
        //        size_t testHashcombine=0;
        //        boost::hash_combine(testHashcombine, etat1);
        //        boost::hash_combine(testHashcombine, vitesse1);
        //        boost::hash_combine(testHashcombine, etat2);
        //        size_t testHashcombine2=0;
        //        boost::hash_combine(testHashcombine2, etat1);
        //        boost::hash_combine(testHashcombine2, vitesse2);
        //        boost::hash_combine(testHashcombine2, etat1);
        //        testGen[testHashcombine] = 0.2;
        //        testGen[testHashcombine2] = 0.5;
        //        cout << testHashcombine << endl;
        //        cout << testHashcombine2 << endl;
        //        vector<int> testtot;testtot.push_back(2);testtot.push_back(2);testtot.push_back(1);testtot.push_back(1);testtot.push_back(2);
        //        vector<int> testtotbis;testtotbis.push_back(2);testtotbis.push_back(2);testtotbis.push_back(2);testtotbis.push_back(2);testtotbis.push_back(2);
        //        cout << boost::hash_value(testtot) << endl;
        //        cout << boost::hash_value(testtotbis) << endl;
        //        
        //        vector<int> testT,testT2;
        //        testT.insert(testT.end(), etat1.begin(),etat1.end());
        //        testT.insert(testT.end(), vitesse1);
        //        testT.insert(testT.end(), etat2.begin(),etat2.end());
        //        testT2.insert(testT2.end(), etat1.begin(),etat1.end());
        //        testT2.insert(testT2.end(), vitesse2);
        //        testT2.insert(testT2.end(), etat1.begin(),etat1.end());
        //        cout << boost::hash_value(testT) << endl;
        //        cout << boost::hash_value(testT2) << endl;
        
        int iter_Proba = 0;
        while (true) {
                iter_Proba++;
                if (comparaison_boucle_ProbaMatrix(Energie_MatrixProba,Energie_MatrixProbaPREC,epsilonProba_VI))
                        break;
                Energie_MatrixProbaPREC = Energie_MatrixProba;
                iter_Proba++;
                vector<int> etatx,etaty; int vitesseProba; double probaxVitessey;
                for (unordered_map<size_t, vector<int> >::iterator it_etatx = Etat_TableHachage_Proba.begin(); it_etatx != Etat_TableHachage_Proba.end(); it_etatx++) {
                        etatx = it_etatx->second;
                        //                        cout << "====================> " << etatx << endl;
                        //                        if (etatx[0]==2 && etatx[1]==2)
                        //                                cout << "test" << endl;
                        vector<double> EnergieChoixVitesse;
                        for (vector<int>::iterator it_vitesse = Vitesses_TableHachage_Proba[it_etatx->first].begin(); it_vitesse != Vitesses_TableHachage_Proba[it_etatx->first].end(); it_vitesse++) {
                                vitesseProba = *it_vitesse;
                                //                                cout << " %%%%%% Speed: " << vitesseProba << endl;
                                double Energie = cout_nrj(vitesseProba,max_speeds);
                                for (unordered_map<size_t, vector<int> >::iterator it_etaty = Etat_TableHachage_Proba.begin(); it_etaty != Etat_TableHachage_Proba.end(); it_etaty++) {
                                        vector<size_t> EtatProba;
                                        etaty = it_etaty->second;
                                        EtatProba.push_back(it_etatx->first); EtatProba.push_back((size_t)vitesseProba); EtatProba.push_back(it_etaty->first);
                                        size_t hash_proba_etat;
                                        //                                        boost::hash_combine(hash_proba_etat, etatx);
                                        //                                        boost::hash_combine(hash_proba_etat, vitesseProba);
                                        //                                        boost::hash_combine(hash_proba_etat, etaty);
                                        vector<int> testT2_VI;
                                        testT2_VI.insert(testT2_VI.end(), etatx.begin(),etatx.end());
                                        testT2_VI.insert(testT2_VI.end(), vitesseProba);
                                        testT2_VI.insert(testT2_VI.end(), etaty.begin(),etaty.end());
                                        hash_proba_etat = boost::hash_value(testT2_VI);
                                        
                                        //                                        boost::hash_value(EtatProba)
                                        std::unordered_map<size_t,double>::const_iterator trouver = Value_MatriceProba_TableHachageValue.find(hash_proba_etat);
                                        if (trouver != Value_MatriceProba_TableHachageValue.end()) {
                                                //                                                cout << "     Et => " << etaty << endl;
                                                //                                                cout << "     Etat: " << hash_proba_etat << endl;
                                                //                                                cout << it_etatx->first << " " << vitesseProba << "  " << it_etaty->first << endl;
                                                //                                                cout << etatx << vitesseProba << " " << etaty;
                                                probaxVitessey = Value_MatriceProba_TableHachageValue[hash_proba_etat];
                                                //                                                cout << "           à " << probaxVitessey << endl;
                                        } else {
                                                probaxVitessey = 0;
                                        }
                                        Energie += discount_factor * probaxVitessey*Energie_MatrixProbaPREC[it_etaty->first];
                                }
                                EnergieChoixVitesse.push_back(Energie);
                        }
                        vector<double>::iterator it_pos = min_element(EnergieChoixVitesse.begin(),EnergieChoixVitesse.end());
                        int dist = (int)distance(EnergieChoixVitesse.begin(), it_pos);
                        Energie_MatrixProba[it_etatx->first] = EnergieChoixVitesse[dist];
                        Vitesse_MatrixProba[it_etatx->first] = Vitesses_TableHachage_Proba[it_etatx->first][dist];
                        //                        cout << EnergieChoixVitesse[dist] << "  " << Vitesses_TableHachage_Proba[it_etatx->first][dist] << endl;
                }
                // @TODO Affichage
                //                        cout << "------------" << endl;
                //                        for (unordered_map<size_t, vector<int> >::iterator it_affiche = Etat_TableHachage_Proba.begin(); it_affiche != Etat_TableHachage_Proba.end(); it_affiche++) {
                //                                cout << "etat " << it_affiche->second;
                //                                cout << "Vitesse " << Vitesse_MatrixProba[it_affiche->first] << endl;
                //                                cout << "ValueEnergie " << Energie_MatrixProba[it_affiche->first] << endl;
                //                        }
        }
        cout << " Value Iteration sur espace visité converge en " << iter_Proba << " itérations pour " << epsilonProba_VI << endl;
        cout << "=================== " << endl;
        for (unordered_map<size_t, vector<int> >::iterator it_affiche = Etat_TableHachage_Proba.begin(); it_affiche != Etat_TableHachage_Proba.end(); it_affiche++) {
                cout << "etat " << it_affiche->second;
                cout << "Vitesse " << Vitesse_MatrixProba[it_affiche->first] << endl;
                cout << "ValueEnergie " << Energie_MatrixProba[it_affiche->first] << endl;
                cout << "-------------" << endl;
        }
        
        // Attention on doit passer de l'espace reduit à l'espace general
        vector<int> etat_MatrixProba(max_deadline,0); int vitesse_MatrixProba = 0;
        for (std::unordered_map<size_t,vector<int> >::const_iterator itetat = Etat_TableHachage_Proba.begin(); itetat != Etat_TableHachage_Proba.end(); itetat++) {
                for (int i=0; i < max_deadline; i++)
                        etat_MatrixProba[i]=0;
                for (int i=0; i<itetat->second.size(); i++) {
                        for (int kl=1; kl<=max_deadline; kl++) {
                                if (itetat->second[i+1]==kl)
                                        for (int ij=kl-1; ij<max_deadline; ij++)
                                                etat_MatrixProba[ij]+=itetat->second[i];
                        }
                        i++;
                }
                EspaceEtat_MatrixProba.push_back(etat_MatrixProba);
                vitesse_MatrixProba = Vitesse_MatrixProba[itetat->first];
                VitesseGen_MatrixProb.push_back(vitesse_MatrixProba);
        }
        
        // @TODO Affichage à rajouter
        for (int ik=0; ik<EspaceEtat_MatrixProba.size(); ik++) {
                for (int ikk=0; ikk<(int)(EspaceEtat_MatrixProba[ik].size())-1; ikk++) {
                        cout << EspaceEtat_MatrixProba[ik][ikk] << ",";
                }
                cout << EspaceEtat_MatrixProba[ik][(int)(EspaceEtat_MatrixProba[ik].size())-1] << endl;
                cout << VitesseGen_MatrixProb[ik] << endl;
                cout << "=======================================" << endl;
        }
        
        //        // @TODO comparer VI à VI Papprise
        //        
        //        
        //        vector<vector<int> > espace_detat_initInt;
        //        vector<int> etatBis;
        //        vector<int> VitessesChoisiesOA;
        //        for (int i=0; i<espace_detat_init.size(); i++) {
        //                etatBis.erase(etatBis.begin(), etatBis.end());
        //                for (int j=0; j<espace_detat_init[i].size(); j++) {
        //                        etatBis.push_back(espace_detat_init[i][j]);
        //                }
        //                espace_detat_initInt.push_back(etatBis);
        //        }
        //        
        //        // Calcul des positions des etats de VI, qui on été parcourus dans le learning.
        //        vector<int> PosEtat_MatrixProba;
        //        for (int i=0; i<EspaceEtat_MatrixProba.size(); i++) {
        //                vector<vector<int> >::iterator it = find(espace_detat_initInt.begin(), espace_detat_initInt.end(), EspaceEtat_MatrixProba[i]);
        //                if (it!=EspaceEtat_MatrixProba.end()) {
        //                        int indice_sortie = (int)(distance(espace_detat_initInt.begin(),it));
        //                        PosEtat_MatrixProba.push_back(indice_sortie);
        //                }
        //        }
        //        
        //        
        //        bool comparaisonEnergie = true;
        //        bool VI = false;
        //        
        //        vector<double> EnergieOrdonnerProv_Specifique,EnergieOrdonnerProv_SpecifiqueQl2;
        //        
        //        vector<vector<int> > EspaceEtatTEST_test = EspaceEtat_MatrixProba;
        //        vector<int> VitesseGen_test = VitesseGen_MatrixProb;
        //        vector<double> PctEtatVisit;
        //        vector<double> cas_MatrixProba;
        //        vector<int>
        //        int nb_vitesses_test = 3;
        //        
        //        PctEtatVisit = Pct_Etat_visiter(nb_vitesses_test,  discount_factor,  matrix_job,  EspaceEtatTEST_test,  VitesseGen_test,  max_speeds, EspaceEtatTEST_test,  max_deadline,  PosEtat);
        //        cas_MatrixProba = CalculEnergieParEtat(nb_vitesses_test,  discount_factor,  matrix_job,  EspaceEtatTEST_test,  VitesseGen_test,  max_speeds, espace_detat_initInt,  max_deadline,  PosEtat,espace_detat_bis2,PctEtatVisit,VI,EnergieOrdonnerProv_Specifique);
        //        cout << "CAS MATRIX APPRENTISSAGE PROBA, cout en letat (0,0): " << cas_MatrixProba[0] << endl;
        //
        
        //                EspaceEtatTEST =  espace_detat_initInt ;
        //                vector<int> vitesseVIInt;
        //                for (int i=0; i<sortie_VI[1][0].size(); i++) {
        //                        vitesseVIInt.push_back(sortie_VI[1][0][i]);
        //                }
        //                VitesseGen = vitesseVIInt;
        //                VI=true;
        //
        //                PctEtatVisit.erase(PctEtatVisit.begin(),PctEtatVisit.end());
        //                PctEtatVisit = Pct_Etat_visiter(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, EspaceEtatTEST,  max_deadline,  PosEtat);
        //                nrjVI = CalculEnergieParEtat(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  vitesseVIInt,  max_speeds, espace_detat_initInt,  max_deadline,  PosEtat,espace_detat_bis2,PctEtatVisit,VI,EnergieOrdonnerProv_Specifique);
        cout << "fin VI" << endl;
        cout << endl;
        
        return 0;
}

int TestGeneral(int nb_pas_iterationt, mt19937 generator,uniform_real_distribution<double> dis, int max_size, int max_deadline, int T, int max_speeds, int max_period, map<int, vector<Job> > matrix_job, map<int, vector<Job> > res_matrix_job,int sample, bool cas_reduit, int res_max_deadline,int reduction_deadline, int nb_pas_iteration ){
        
        //        bool Aleatoire = true;
        //        if (Aleatoire) {
        //                //                srand((unsigned)time(NULL));
        //                int initGraine = (unsigned)time(NULL)*(nb_pas_iterationt+1)/1000;
        //                srand(initGraine);
        //                //                srand(1568913785);
        //                //                srand(1569399409);
        //                //                srand(1569446488);
        //                //                srand(1569935831);
        //                //                srand(1570216572);
        //                //                srand(2423672);
        //                //                srand(3974463);
        //                cout << "time intialisation: " << initGraine << endl;
        //                RandomisatioMatrixJob(matrix_job, max_deadline, max_size);
        //        }
        
        vector<vector<double> > espace_detat_bis, espace_detat_init;
        espace_detat_init = creation_espace_detat(max_size,max_deadline,espace_detat_bis);
        
        //        // Initilaise les jobs differement
        //        srand((unsigned)time(NULL));
        
        
        // INITIALISATION Generateur Aleatoire
        //        srand(1000);generator.seed(30);
        //        generator.seed((unsigned)time(NULL));
        
        //        srand(1000); generator.seed(123);
        
        bool affichage_etat = false;
        if (affichage_etat) {
                cout << "taille de l'espace detat " << espace_detat_init.size() << endl;
                Affiche(espace_detat_init);
        }
        
        /*************************************************************************/
        // MODIFI DU DISCOUNT à 0.90 pour Qlearning et les simulations
        double discount_factor = 0.90;
        /*************************************************************************/
        
        vector<vector<vector<double> > > sortie_backward, sortie_VI;
        /*************************************************************************/
        // BACKWARD
        // sortie_backward[0] nrj (taille T)
        // sortie_backward[1] vitesse (taille T)
        /*************************************************************************/
        bool calcul_backward=false, calcul_vi = true, calcul_Qlearning= true;
        
        if (calcul_backward) {
                sortie_backward = backward_resolution(discount_factor,T, matrix_job , max_deadline, max_size, max_speeds, max_period, espace_detat_init);
        }
        
        /*************************************************************************/
        // VALUE ITERATION
        // sortie_VI[0] nrj (taille nbre de période différentes)
        // sortie_VI[1] vitesse (taille nbre de période différentes)
        // sortie_VI[2] le reste, \ie nbre d'itération et valeur de sortie
        /*************************************************************************/
        
        double valueVI0 = 0;
        // affiche VI que dans la première itération
        if (calcul_vi) {
                //                cout << "value iteration " << endl;
                sortie_VI = value_iteration(discount_factor,matrix_job, max_deadline,max_size,max_speeds,max_period,espace_detat_init);
                //                cout << "nbre itération de VI: " << sortie_VI[2][0];
                sortie_backward =sortie_VI;
                bool EnregistrerVI = false;
                if (EnregistrerVI)
                        Fichier_Enregistrer_VI(sortie_VI);
                //@TODO afficher etat/vitesse chosiie par VI
                bool  afficheVI = true; //@ADDD @ENLEVER
                if (afficheVI) {
                        for (int jk=0; jk<espace_detat_bis.size();jk++)
                                cout << espace_detat_bis[jk] <<  "==  VI: état " << jk << " ==> vitesse: " << sortie_VI[1][0][jk] <<  " et Energie : " << sortie_VI[0][0][jk] << endl;
                }
                vector<double> etat0(max_deadline,0);
                vector<vector<double> >::iterator it_O_VI = find(espace_detat_bis.begin(),espace_detat_bis.end(),etat0);
                if (it_O_VI != espace_detat_bis.end()) {
                        int distO = (int)distance(espace_detat_bis.begin(), it_O_VI);
                        valueVI0 = sortie_VI[0][0][distO];
                } else {
                        cout << "PROBLEME PAS DETAT DEPART" << endl;
                }
        }
        
        /****************************************************************************************************************************************/
        /***                          PARTIE SIMULATION, simulation_restreint COME FROM Apprentissage_Matrice_Transition_general              ***/
        /****************************************************************************************************************************************/
        
        bool learning = true;
        if (learning) {
                
                vector<vector<double> > Matrice_transition_gen;
                vector<int> vitesse_gen_gen,Etatvisiter;
                vector<vector<int> > espace_detat_bis2, espace_detat_init2,Espace_detat_reduit_appris_gen;
                espace_detat_init2 = creation_espace_detat(max_size,max_deadline,espace_detat_bis2);
                affichage_etat = false;
                if (affichage_etat)
                        Affiche(espace_detat_bis2);
                
                //                int max_vitesse_gen = max_speeds;
                
                //        cout << "== Affiche espace detat ==  " << espace_detat_bis2.size() <<  endl;
                
                float temps_Apprentissage; clock_t t1_Apprentissage, t2_Apprentissage; t1_Apprentissage= clock(); // gestion du temps
                
                /*** NBRE simulation ***/
                int nb_simulation_apprentissage = 10000;
                
                // Création de l'ensemble de vitesses utilisé
                vector<int> EnsembleVitesses;
                for (int i=0; i<max_speeds; i++) {
                        EnsembleVitesses.push_back(i);
                }
                
                unordered_map<size_t,int> Vitesse_TableHachage;
                unordered_map<size_t,vector<int> > Etat_TableHachage;
                vector<vector<double> > ConvergenceRate;
                vector<vector<double> > SortieValueNrjParIterationProbabilite,SortieValueNrjParIterationQlearning;
                
                /*** Apprentissage de la matrice de Proba ***/
                // Attention on doit passer de l'espace reduit à l'espace general
                vector<vector<int> > EspaceEtat_MatrixProba;
                vector<int> VitesseGen_MatrixProb;
                // @TODO TOADD
                double epsilonProba_VI = 0.001;
                double epsilon_Proba = 0.001;
                int nb_simu_apprentissage = 101;
                Apprentissage_Matrice_proba(nb_simu_apprentissage,espace_detat_init,SortieValueNrjParIterationProbabilite,discount_factor,generator,dis,max_period,max_size,max_deadline,max_speeds,matrix_job,EspaceEtat_MatrixProba,VitesseGen_MatrixProb,epsilon_Proba,epsilonProba_VI);
                
                cout << "VALUE P pour sum(pivi) et v(0)=> " << SortieValueNrjParIterationProbabilite << endl;
                
                vector<double> EcartAvecOptimal2, EcartAvecOptimal3;
                
                unordered_map<size_t,int> VitesseChoisie_TableHachage2,VitesseChoisie_TableHachage;
                unordered_map<size_t,vector<int> > Etat_TableHachage2;
                unordered_map<size_t,int> NbrePassage_TableHachage2;
                
                int nb_vitesses = 2;
                nb_simu_apprentissage = 10000;
                unordered_map<size_t,vector<double> > Energie_TableHachage_Specifique2,Energie_TableHachage_Specifique3;
                //                QLearning_espace_compact_multiEtatsVisiter( EspaceEtat_MatrixProba,vitesse_gen_gen,VitesseGen_MatrixProb, espace_detat_init,espace_detat_bis2,EcartAvecOptimal2,valueVI0,nb_vitesses,generator,dis,discount_factor,max_deadline, max_size, max_period, matrix_job,nb_simulation_apprentissage,EnsembleVitesses,VitesseChoisie_TableHachage2,Etat_TableHachage2, NbrePassage_TableHachage2,Energie_TableHachage_Specifique2,false);
                QLearning_espace_compact_multiEtatsVisiter(EspaceEtat_MatrixProba,vitesse_gen_gen,VitesseGen_MatrixProb,espace_detat_init,espace_detat_bis2,EcartAvecOptimal2,valueVI0,nb_vitesses,generator,dis,discount_factor,max_deadline,max_size,max_period,matrix_job,nb_simulation_apprentissage,EnsembleVitesses,VitesseChoisie_TableHachage2,Etat_TableHachage2,NbrePassage_TableHachage2,Energie_TableHachage_Specifique2,false, SortieValueNrjParIterationQlearning,ConvergenceRate);
                
                
                //@ADDD cout << " ======================> Apprentissage 3 vitesses " << endl;
                nb_vitesses = 3;
                unordered_map<size_t,int> NbrePassage_TableHachage;
                
                nb_simulation_apprentissage = 10001;
                //QLearning_espace_compact(nb_vitesses,generator,dis,discount_factor,max_deadline, max_size, max_period, matrix_job,nb_simulation_apprentissage,EnsembleVitesses,VitesseChoisie_TableHachage,Etat_TableHachage, NbrePassage_TableHachage);
                //                QLearning_espace_compact_multiEtatsVisiter(EspaceEtat_MatrixProba,vitesse_gen_gen,VitesseGen_MatrixProb,espace_detat_init,espace_detat_bis2,EcartAvecOptimal3,valueVI0,nb_vitesses,generator,dis,discount_factor,max_deadline, max_size, max_period, matrix_job, nb_simulation_apprentissage,EnsembleVitesses,Vitesse_TableHachage,Etat_TableHachage, NbrePassage_TableHachage,Energie_TableHachage_Specifique3,false);
                
                QLearning_espace_compact_multiEtatsVisiter(EspaceEtat_MatrixProba,vitesse_gen_gen,VitesseGen_MatrixProb,espace_detat_init,espace_detat_bis2,EcartAvecOptimal3,valueVI0,nb_vitesses,generator,dis,discount_factor,max_deadline,max_size,max_period,matrix_job,nb_simulation_apprentissage,EnsembleVitesses,VitesseChoisie_TableHachage,Etat_TableHachage,NbrePassage_TableHachage,Energie_TableHachage_Specifique3,false,SortieValueNrjParIterationQlearning,ConvergenceRate);
                
                cout << "VALUE Ql pour sum(pivi) et v(0)=> " << SortieValueNrjParIterationQlearning << endl;
                cout << "taux de convergence pour letat 0: " << ConvergenceRate << endl;
                
                nb_simulation_apprentissage=10000;
                
                nb_vitesses = 2;
                unordered_map<size_t,int> VitesseChoisie_TableHachage3;
                unordered_map<size_t,vector<int> > Etat_TableHachage3;
                unordered_map<size_t,int> NbrePassage_TableHachage3;
                QLearning_espace_compact(nb_vitesses,generator,dis,discount_factor,max_deadline, max_size, max_period, matrix_job,nb_simulation_apprentissage,EnsembleVitesses,VitesseChoisie_TableHachage3,Etat_TableHachage3, NbrePassage_TableHachage3,espace_detat_init,sortie_VI[1][0]);
                // @TODO test sur 1000 cas different avec seed différentes et en commençant à 0
                EcartAvecOptimal.push_back(EcartAvecOptimal3);
                
                nb_vitesses = 3;
                unordered_map<size_t,int> VitesseChoisie_TableHachage4;
                unordered_map<size_t,vector<int> > Etat_TableHachage4;
                unordered_map<size_t,int> NbrePassage_TableHachage4;
                QLearning_espace_compact(nb_vitesses,generator,dis,discount_factor,max_deadline, max_size, max_period, matrix_job,nb_simulation_apprentissage,EnsembleVitesses,VitesseChoisie_TableHachage4,Etat_TableHachage4, NbrePassage_TableHachage3, espace_detat_init,sortie_VI[1][0]);
                
                // Attention on doit passer de l'espace reduit à l'espace general
                vector<vector<int > > espace_detat_bis22; vector<int> vitesse_gen_gen2;
                vector<int> etat2(max_deadline,0); int vitesse2 = 0;
                for (std::unordered_map<size_t,vector<int> >::const_iterator itetat = Etat_TableHachage2.begin(); itetat != Etat_TableHachage2.end(); itetat++) {
                        for (int i=0; i < max_deadline; i++)
                                etat2[i]=0;
                        for (int i=0; i<itetat->second.size(); i++) {
                                for (int kl=1; kl<=max_deadline; kl++) {
                                        if (itetat->second[i+1]==kl)
                                                for (int ij=kl-1; ij<max_deadline; ij++)
                                                        etat2[ij]+=itetat->second[i];
                                }
                                i++;
                        }
                        espace_detat_bis22.push_back(etat2);
                        vitesse2 = VitesseChoisie_TableHachage2[itetat->first];
                        vitesse_gen_gen2.push_back(vitesse2);
                }
                // // @TODO Affichage à rajouter
                //        cout << "v2" << endl;
                //        for (int ik=0; ik<espace_detat_bis22.size(); ik++) {
                //                for (int ikk=0; ikk<(int)(espace_detat_bis22[ik].size())-1; ikk++) {
                //                        cout << espace_detat_bis22[ik][ikk] << ",";
                //                }
                //                cout << espace_detat_bis22[ik][(int)(espace_detat_bis22[ik].size())-1] << endl;
                //                cout << vitesse_gen_gen2[ik] << endl;
                //                cout << "=======================================" << endl;
                //        }
                //        cout << "v3" << endl;
                
                //        /**** COMPARAISON DES RESULTATS ****/
                //        int Nbiter=0;
                //        vector<int> etat_courantv3, etat_suivantv3, etat_courant_OA,etat_suivant_OA, etat_courantv2, etat_suivantv2;
                //        etat_courantv3.erase(etat_courantv3.begin(),etat_courantv3.end());
                //        etat_courantv3.push_back(0); etat_courantv3.push_back(0);
                //        etat_courantv2.erase(etat_courantv2.begin(),etat_courantv2.end());
                //        etat_courantv2.push_back(0); etat_courantv2.push_back(0);
                //        
                //        etat_courant_OA.push_back(0); etat_courant_OA.push_back(0);
                //        
                //        int vitesseQlv3 = 0, vitesseQlv2=0;
                //        int vitesse_OA = 0, vitesseVI=0;
                //        vector<vector<int> > job_arrive;
                //        int ct,dt;
                //        double energie_Qlearning_totv2=0,energie_Qlearning_totv3=0,energie_OA_tot=0,energie_VI_tot=0;
                //        
                //        int pos_etat_suiv, pos_etat_cour = 0;
                //        
                //        while (Nbiter < nb_simulation_apprentissage) {
                //                job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
                //                ct=job_arrive[0][0]; dt=job_arrive[1][0];
                //                
                //                // Qlearning 2 vitesses
                //                Changement_Etat_Espace_Compact(etat_courantv2,etat_suivantv2,vitesseQlv2,ct,dt);
                //                energie_Qlearning_totv2 +=  pow(discount_factor,Nbiter) * cout_nrj_learning(vitesseQlv2, max_speeds,0);
                //                vitesseQlv2 = VitesseChoisie_TableHachage2[boost::hash_value(etat_suivantv2)];
                //                etat_courantv2=etat_suivantv2;
                //                
                //                // Qlearning 3 vitesses
                //                Changement_Etat_Espace_Compact(etat_courantv3,etat_suivantv3,vitesseQlv3,ct,dt);
                //                energie_Qlearning_totv3 +=  pow(discount_factor,Nbiter) * cout_nrj_learning(vitesseQlv3, max_speeds,0);
                //                vitesseQlv3 = VitesseChoisie_TableHachage[boost::hash_value(etat_suivantv3)];
                //                etat_courantv3=etat_suivantv3;
                //                
                //                // Optimal Available
                //                Changement_Etat_Espace_Compact(etat_courant_OA,etat_suivant_OA,vitesse_OA,ct,dt);
                //                energie_OA_tot +=  pow(discount_factor,Nbiter) * cout_nrj_learning(vitesse_OA, max_speeds,0);
                //                vitesse_OA = calcul_OA_espace_compact(etat_suivant_OA);
                //                etat_courant_OA=etat_suivant_OA;
                //                
                //                // Value Iteration
                //                if (calcul_vi) {
                //                        pos_etat_suiv = recherche_etat_suiv(pos_etat_cour,dt,ct,vitesseVI,espace_detat_init);
                //                        energie_VI_tot += pow(discount_factor,Nbiter) * cout_nrj_learning(vitesseVI, max_speeds,0);
                //                        vitesseVI = sortie_VI[1][0][pos_etat_suiv];
                //                        pos_etat_cour = pos_etat_suiv;
                //                }
                //                
                //                Nbiter++;
                //        }
                //        
                //        cout << "==================== COMPARAISON QV3, QV3, VI et OA ==================== avec discoutnfactor= " << discount_factor << " ET SIMU: " << nb_simulation_apprentissage <<  endl;
                //        cout << "Diff 100 * (OA-Qv2)/Qv2 :  " << 100*(energie_OA_tot - energie_Qlearning_totv2)/energie_Qlearning_totv2 << endl;
                //        cout << "Diff 100 * (OA-Qv3)/Qv3 :  " << 100*(energie_OA_tot - energie_Qlearning_totv3)/energie_Qlearning_totv3 << endl;
                //        if (calcul_vi)
                //                cout << "Diff 100 * (OA-VI)/VI :  " << 100*(energie_OA_tot - energie_VI_tot)/energie_VI_tot << endl;
                
                vector<vector<vector<int> > > VitesseEtatCompact;
                //                int i=0;
                std::unordered_map<size_t,int>::const_iterator it4 = VitesseChoisie_TableHachage.begin();
                for (std::unordered_map<size_t,vector<int> >::const_iterator it = Etat_TableHachage.begin(); it != Etat_TableHachage.end(); it++) {
                        vector<vector<int> > test;
                        vector<int> test_vitesse; test_vitesse.push_back(it4->second);
                        test.push_back(it->second);test.push_back(test_vitesse);
                        VitesseEtatCompact.push_back(test);
                        it4++;
                }
                
                // @TODO création de vitesse_gen_gen, \ie parcourir la table de hachage Etat_TableHachage, parcourir l'espace detat et faire correspondre la VitesseChoisie_TableHachage et vitesse_gen_gen
                // Attention on doit passer de l'espace reduit à l'espace general
                espace_detat_bis2.erase(espace_detat_bis2.begin(), espace_detat_bis2.end());
                vitesse_gen_gen.erase(vitesse_gen_gen.begin(), vitesse_gen_gen.end());
                vector<int> etat(max_deadline,0); int vitesse = 0;
                for (std::unordered_map<size_t,vector<int> >::const_iterator itetat = Etat_TableHachage.begin(); itetat != Etat_TableHachage.end(); itetat++) {
                        for (int i=0; i < max_deadline; i++)
                                etat[i]=0;
                        
                        for (int i=0; i<itetat->second.size(); i++) {
                                for (int kl=1; kl<=max_deadline; kl++) {
                                        if (itetat->second[i+1]==kl)
                                                for (int ij=kl-1; ij<max_deadline; ij++)
                                                        etat[ij]+=itetat->second[i];
                                }
                                i++;
                        }
                        espace_detat_bis2.push_back(etat);
                        vitesse = VitesseChoisie_TableHachage[itetat->first];
                        vitesse_gen_gen.push_back(vitesse);
                }
                
                // // @TODO Affichage à rajouter
                //        for (int ik=0; ik<espace_detat_bis2.size(); ik++) {
                //                for (int ikk=0; ikk<(int)(espace_detat_bis2[ik].size())-1; ikk++) {
                //                        cout << espace_detat_bis2[ik][ikk] << ",";
                //                }
                //                cout << espace_detat_bis2[ik][(int)(espace_detat_bis2[ik].size())-1] << endl;
                //                cout << vitesse_gen_gen[ik] << endl;
                //                cout << "=======================================" << endl;
                //        }
                
                //        cout << espace_detat_bis2.size() << endl;
                
                /*** Learning cas espace general, complet [w(1),...,w(\Delta)]          ***/
                
                //                cout << "================================================ CAS LEARNING ESPACE COMPLET ================================================" << endl;
                //        srand(1000); generator.seed(123);
                vector<vector<double> > Energie_BIS;
                
                
                /************************************************ @TODO Calcul de l'Energie ************************************************/
                
                // Affiche résultat QI vs OA
                
                // @TODO Implementer PI et non VI, comme ceal on peut utiliser des discounst factor très faible
                vector<vector<int> > espace_detat_initInt;
                vector<int> etatBis;
                vector<int> VitessesChoisiesOA;
                for (int i=0; i<espace_detat_init.size(); i++) {
                        etatBis.erase(etatBis.begin(), etatBis.end());
                        for (int j=0; j<espace_detat_init[i].size(); j++) {
                                etatBis.push_back(espace_detat_init[i][j]);
                        }
                        espace_detat_initInt.push_back(etatBis);
                }
                
                // Calcul des positions des etats de VI, qui on été parcourus dans le learning.
                vector<int> PosEtat;
                for (int i=0; i<espace_detat_bis2.size(); i++) {
                        vector<vector<int> >::iterator it = find(espace_detat_initInt.begin(), espace_detat_initInt.end(), espace_detat_bis2[i]);
                        if (it!=espace_detat_bis2.end()) {
                                int indice_sortie = (int)(distance(espace_detat_initInt.begin(),it));
                                PosEtat.push_back(indice_sortie);
                        }
                }
                
                // Calcul  de la politique de OA pour les etats de espace_detat_initInt.
                for (int i=0; i<espace_detat_init.size(); i++) {
                        VitessesChoisiesOA.push_back(calcul_vitesse_OA(espace_detat_init[i]));
                }
                
                //        int pos_i=0;
                //        cout << "Nombre de vitesses choisie: " << nb_vitesses << endl;
                
                // @TODO ADD POUR AVOIR COMMENTAIRE
                // @ADDD /***/
                //                for (int i=0; i<espace_detat_bis2.size(); i++) {
                //                        int vitesseOA,vitesseVI;
                //                        vector<vector<int> >::iterator it = find(espace_detat_initInt.begin(),espace_detat_initInt.end(),espace_detat_bis2[i]);
                //                        vector<vector<int> >::iterator it2 = find(espace_detat_bis22.begin(),espace_detat_bis22.end(),espace_detat_bis2[i]);
                //                        vector<vector<int> >::iterator itVI = find(espace_detat_initInt.begin(),espace_detat_initInt.end(),espace_detat_bis2[i]);
                //                        if (it!=espace_detat_bis2.end()) {
                //                                //                        int dist = (int)distance(espace_detat_initInt.begin(),it);
                //                                cout << "| " << espace_detat_bis2[i];
                //                                cout << "Ql3 = " << vitesse_gen_gen[i] << endl;
                //                                //                                cout << " OA = " << VitessesChoisiesOA[i] << endl; //<< " vs VI " << sortie_VI[1][0][PosEtat[i]] << endl;
                //                        }
                //                        if (it2!=espace_detat_bis22.end()) {
                //                                int dist = (int)distance(espace_detat_bis22.begin(), it2);
                //                                //                                cout << "Ql2 = " << vitesse_gen_gen2[dist] << endl;
                //                        }
                //                        if (itVI != espace_detat_initInt.end()) {
                //                                int dist = (int)distance(espace_detat_initInt.begin(), itVI);
                //                                cout << "VI = " << sortie_VI[1][0][dist] << endl;
                //                                cout << "OA = " << VitessesChoisiesOA[dist] << endl;
                //                                vitesseVI = sortie_VI[1][0][dist];
                //                                vitesseOA = VitessesChoisiesOA[dist];
                //                        }
                //                        if (vitesseOA > vitesseVI) {
                //                                cout << "ATTENTION ===> vitesses inversé" << endl;
                //                                cout << endl;
                //                        }
                //                }
                /*****/
                
                // Calcul des positions des etats de VI, qui on été parcourus dans le learning.
                vector<int> PosEtat_MatrixProba;
                for (int i=0; i<EspaceEtat_MatrixProba.size(); i++) {
                        vector<vector<int> >::iterator it = find(espace_detat_initInt.begin(), espace_detat_initInt.end(), EspaceEtat_MatrixProba[i]);
                        if (it!=espace_detat_bis2.end()) {
                                int indice_sortie = (int)(distance(espace_detat_initInt.begin(),it));
                                PosEtat_MatrixProba.push_back(indice_sortie);
                        }
                }
                
                
                vector<vector<int> > EspaceEtatTEST =  espace_detat_bis2; // espace_detat_initInt; espace_detat_bis2
                vector<int> VitesseGen = vitesse_gen_gen; //sortie_VI[1][0]; // VitessesChoisiesOA; vitesse_gen_gen
                vector<double> PctEtatVisit;
                
                bool comparaisonEnergie = true;
                bool VI = false;
                
                vector<double> EnergieOrdonnerProv_Specifique,EnergieOrdonnerProv_SpecifiqueQl2;
                
                if (espace_detat_bis2.size() != EspaceEtat_MatrixProba.size()) {
                        cout << "tous les etats n'ont pas été visités par matriceProba: " << EspaceEtat_MatrixProba.size() << " < " << espace_detat_bis2.size() << endl;
                        cout << endl;
                }
                
                if (comparaisonEnergie) {
                        /*** Rajout de la comparaison du cout de la politique de MatrixProba avec l'apprentissage de la matrice de Proba ***/
                        vector<vector<int> > EspaceEtatTEST = EspaceEtat_MatrixProba;
                        vector<int> VitesseGen = VitesseGen_MatrixProb;
                        vector<double> PctEtatVisit;
                        vector<double> cas_MatrixProba;
                        PctEtatVisit = Pct_Etat_visiter(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, EspaceEtatTEST,  max_deadline,  PosEtat_MatrixProba);
                        cas_MatrixProba = CalculEnergieParEtat(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, EspaceEtatTEST,  max_deadline,  PosEtat_MatrixProba,EspaceEtatTEST,PctEtatVisit,VI,EnergieOrdonnerProv_Specifique);
                        cout << "CAS MATRIX APPRENTISSAGE PROBA, cout en letat (0,0): " << cas_MatrixProba[1] << endl;
                        
                        vector<double> EnergieOAQl2Ql3VI,Etat1_EnergieOAQl2Ql3VI;
                        vector<double> nrjOA,nrjQl2,nrjQl3,nrjVI;
                        //                cout << "=================== TEST Ql3 ===================" << endl;
                        EspaceEtatTEST =  espace_detat_bis2; // espace_detat_initInt; espace_detat_bis2
                        VitesseGen = vitesse_gen_gen; //sortie_VI[1][0]; // VitessesChoisiesOA; vitesse_gen_gen
                        PctEtatVisit = Pct_Etat_visiter(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, EspaceEtatTEST,  max_deadline,  PosEtat);
                        nrjQl3 = CalculEnergieParEtat(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, espace_detat_initInt,  max_deadline,  PosEtat,espace_detat_bis2,PctEtatVisit,VI,EnergieOrdonnerProv_Specifique);
                        
                        //                cout << "=================== TEST Ql2 ===================" << endl;
                        //                        EspaceEtatTEST =  espace_detat_bis22; VitesseGen = vitesse_gen_gen2;
                        //                        PctEtatVisit.erase(PctEtatVisit.begin(),PctEtatVisit.end());
                        //                        PctEtatVisit = Pct_Etat_visiter(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, EspaceEtatTEST,  max_deadline,  PosEtat);
                        nrjQl2 = nrjQl3;//CalculEnergieParEtat(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, espace_detat_initInt,  max_deadline,  PosEtat,espace_detat_bis2,PctEtatVisit,VI,EnergieOrdonnerProv_SpecifiqueQl2);
                        
                        //                cout << "=================== TEST OA ===================" << endl;
                        EspaceEtatTEST =  espace_detat_initInt ;VitesseGen = VitessesChoisiesOA;
                        PctEtatVisit.erase(PctEtatVisit.begin(),PctEtatVisit.end());
                        PctEtatVisit = Pct_Etat_visiter(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, EspaceEtatTEST,  max_deadline,  PosEtat);
                        nrjOA = CalculEnergieParEtat(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, espace_detat_initInt,  max_deadline,  PosEtat,espace_detat_bis2,PctEtatVisit,VI,EnergieOrdonnerProv_Specifique);
                        
                        //                cout << "=================== TEST VI ===================" << endl;
                        EspaceEtatTEST =  espace_detat_initInt ;
                        vector<int> vitesseVIInt;
                        for (int i=0; i<sortie_VI[1][0].size(); i++) {
                                vitesseVIInt.push_back(sortie_VI[1][0][i]);
                        }
                        VitesseGen = vitesseVIInt;
                        VI=true;
                        
                        PctEtatVisit.erase(PctEtatVisit.begin(),PctEtatVisit.end());
                        PctEtatVisit = Pct_Etat_visiter(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, EspaceEtatTEST,  max_deadline,  PosEtat);
                        nrjVI = CalculEnergieParEtat(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  vitesseVIInt,  max_speeds, espace_detat_initInt,  max_deadline,  PosEtat,espace_detat_bis2,PctEtatVisit,VI,EnergieOrdonnerProv_Specifique);
                        //                cout << "=================== FIN TEST SQL ===================" << endl;
                        EnergieOAQl2Ql3VI.push_back(floor(nrjOA[0]*100)/100);EnergieOAQl2Ql3VI.push_back(floor(nrjQl2[0]*100)/100);EnergieOAQl2Ql3VI.push_back(floor(nrjQl3[0]*100)/100);EnergieOAQl2Ql3VI.push_back(floor(nrjVI[0]*100)/100);
                        Etat1_EnergieOAQl2Ql3VI.push_back(floor(nrjOA[1]*100)/100);Etat1_EnergieOAQl2Ql3VI.push_back(floor(nrjQl2[1]*100)/100);Etat1_EnergieOAQl2Ql3VI.push_back(floor(nrjQl3[1]*100)/100);Etat1_EnergieOAQl2Ql3VI.push_back(floor(nrjVI[1]*100)/100);
                        Etat1_EnergieOAQl2Ql3VI.push_back(floor(cas_MatrixProba[1]*100)/100);
                        cout << "                              OA > Ql2 > Ql3 > VI : MatrixProba " << endl;
                        //cout << "Comparaison pour SQL continue: sum(mu_i*v(i)): " << EnergieOAQl2Ql3VI;
                        cout << "Comparaison pour SQL training: v(0): " << Etat1_EnergieOAQl2Ql3VI;
                        cout << "cas MatrixProb: " << cas_MatrixProba[1] << endl;
                        GainMatriceProbabiliteApprise.push_back((cas_MatrixProba[1] - nrjVI[1])/nrjVI[1]);
                        if (floor(nrjOA[1]*100)/100<floor(nrjQl3[1]*100)/100 || floor(nrjOA[1]*100)/100<floor(nrjQl3[1]*100)/100) {
                                cout << "==========================++> PROBLEME / INVERSION" << endl;
                                QlmeilleurOA.push_back(false);
                        } else {
                                QlmeilleurOA.push_back(true);
                        }
                        cout << "VALUE P pour sum(pivi) et v(0)=> " << SortieValueNrjParIterationProbabilite << endl;
                        EnsSortieValueNrjParIterationProbabilite.push_back(SortieValueNrjParIterationProbabilite);
                        cout << "VALUE Ql pour sum(pivi) et v(0)=> " << SortieValueNrjParIterationQlearning << endl;
                        cout << "taux de convergence pour letat 0: " << ConvergenceRate << endl;
                        EnsSortieValueNrjParIterationQlearning.push_back(SortieValueNrjParIterationQlearning);
                        Resultat_sortie.push_back(Etat1_EnergieOAQl2Ql3VI);
                        Resultat_JobExecuter.push_back(matrix_job);
                        
                        //                for (int i=0; i<matrix_job.size(); i++) {
                        //                        cout << "| NEWJOBS |" << endl;
                        //                        cout << "d=" << matrix_job[i].deadline << endl;
                        //                        cout << "c=" << matrix_job[i].taille << endl;
                        //                        job_test.arrival_rate = (double)rand()/RAND_MAX*(1-somme);
                        //                        somme += job_test.arrival_rate;
                        //                        matrix_job[0].push_back(job_test);
                        //                        cout <<"(" << job_test.taille << "," << job_test.deadline  << ")" << "=>" << job_test.arrival_rate << endl;
                        //                }
                        //                cout << endl;
                }
                
                /**** DONE TEST SPECIFIQUE BRUNO ****/
                //                for (int iSpec=0; iSpec < EnergieOrdonnerProv_SpecifiqueQl2.size(); iSpec++) {
                //                        vector<int> add = espace_detat_bis22[iSpec];
                //                        vector<int> addSpec;
                //                        int addSpec_value = 0;
                //                        // Passer de letat general à l'etat compact
                //                        if (add[1]-add[0]>0) {
                //                                addSpec.push_back(add[1]-add[0]);addSpec.push_back(1);
                //                        } else {
                //                                addSpec_value+=1;
                //                        }
                //                        if (add[2]-add[1]>0) {
                //                                addSpec.push_back(add[2]-add[1]);addSpec.push_back(2);
                //                        } else {
                //                                addSpec_value+=1;
                //                        }
                //                        if (add[3]-add[2]>0) {
                //                                addSpec.push_back(add[3]-add[2]);addSpec.push_back(3);
                //                        } else {
                //                                addSpec_value+=1;
                //                        }
                //                        if (addSpec_value==3) {
                //                                addSpec.push_back(0);addSpec.push_back(0);
                //                        }
                //                        size_t test = boost::hash_value(addSpec);
                //                        for (int iSpecTable = 0; iSpecTable < Energie_TableHachage_Specifique2[test].size(); iSpecTable++) {
                //                                Energie_TableHachage_Specifique2[test][iSpecTable] = EnergieOrdonnerProv_SpecifiqueQl2[iSpec];
                //                        }
                //                }
                //                /** @TODO test Bruno **/
                //                unordered_map<size_t,vector<int> > Etat_TableHachage2Spec;
                //                unordered_map<size_t,int> VitesseChoisie_TableHachage2Spec, NbrePassage_TableHachage2Spec;
                //                nb_simulation_apprentissage = 100000;
                //                nb_vitesses = 2;
                //                QLearning_espace_compact_multiEtatsVisiter(nb_vitesses,generator,dis,discount_factor,max_deadline, max_size, max_period, matrix_job,nb_simulation_apprentissage,EnsembleVitesses,VitesseChoisie_TableHachage2Spec,Etat_TableHachage2Spec, NbrePassage_TableHachage2Spec,Energie_TableHachage_Specifique2,true);
                //                
                //                vector<vector<int > > espace_detat_bis22_Spec; vector<int> vitesse_gen_gen2_Spec;
                //                vector<int> etat2_Spec(max_deadline,0); int vitesse2_Spec = 0;
                //                for (std::unordered_map<size_t,vector<int> >::const_iterator itetat = Etat_TableHachage2Spec.begin(); itetat != Etat_TableHachage2Spec.end(); itetat++) {
                //                        for (int i=0; i < max_deadline; i++)
                //                                etat2_Spec[i]=0;
                //                        for (int i=0; i<itetat->second.size(); i++) {
                //                                for (int kl=1; kl<=max_deadline; kl++) {
                //                                        if (itetat->second[i+1]==kl)
                //                                                for (int ij=kl-1; ij<max_deadline; ij++)
                //                                                        etat2_Spec[ij]+=itetat->second[i];
                //                                }
                //                                i++;
                //                        }
                //                        espace_detat_bis22_Spec.push_back(etat2_Spec);
                //                        vitesse2_Spec = VitesseChoisie_TableHachage2Spec[itetat->first];
                //                        vitesse_gen_gen2_Spec.push_back(vitesse2_Spec);
                //                }
                //                
                //                EspaceEtatTEST =  espace_detat_bis22_Spec; VitesseGen = vitesse_gen_gen2_Spec;
                //                PctEtatVisit.erase(PctEtatVisit.begin(),PctEtatVisit.end());
                //                PctEtatVisit = Pct_Etat_visiter(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, EspaceEtatTEST,  max_deadline,  PosEtat);
                //                vector<double> nrjQl2_Specifique;
                //                nrjQl2_Specifique = CalculEnergieParEtat(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, espace_detat_initInt,  max_deadline,  PosEtat,espace_detat_bis2,PctEtatVisit,VI,EnergieOrdonnerProv_SpecifiqueQl2);
                //                cout << " Ql2 Specifique: " << floor(nrjQl2_Specifique[0]*100)/100 << endl;
                //
                
                
                /************************************************ ********************************/
                
                // @DONE Apprentissage sur letat general
                //        Apprentissage_Matrice_Transition_general(generator,dis,discount_factor,max_deadline, max_size, max_period, matrix_job, espace_detat_bis2, Matrice_transition_gen, max_vitesse_gen, vitesse_gen_gen,nb_simulation_apprentissage,Etatvisiter, sortie_VI, Energie_BIS);
                
                t2_Apprentissage = clock(); temps_Apprentissage = (float)(t2_Apprentissage-t1_Apprentissage)/CLOCKS_PER_SEC;
                //        cout << "temps APPRENTISSAGE (min): " << temps_Apprentissage/60 << endl;// gestion du temps
                
                // AFFICHE *DIFFERENCE* de vitesses choisies pour VI vs Qlearning => etat/vitesse
                bool AffichageVIvsQl = false;
                if (AffichageVIvsQl)
                        Affichage_VIvsQl(Etatvisiter,sortie_VI,vitesse_gen_gen,espace_detat_bis2);
                
                bool AffichageOAvsQl = false;
                
                if (AffichageOAvsQl) {
                        cout << " <<<<<<<<<<<<<<< Etats différents >>>>>>>>>>>>>>>> " << endl;
                        Affichage_OAvsQl(vitesse_gen_gen,espace_detat_bis2);
                }
                
                bool AfficheQMatrix = false;
                //        cout << "========================================================= ESPACE GENERAL ============================================================================" << endl;
                if (AfficheQMatrix) {
                        vector<int> etat_diff;
                        cout << "taille espace detat reduit " << espace_detat_bis2.size() << endl;
                        for (int jk=0; jk<espace_detat_bis2.size();jk++) {
                                //                if ( espace_detat_bis2[jk][0]==0 && espace_detat_bis2[jk][1]==1 && espace_detat_bis2[jk][2]==5) {
                                
                                //                if (calcul_vitesse_OA(espace_detat_bis2[jk]) != vitesse_gen_gen[jk]) {
                                //                cout << "DIFFERENCE" << endl;
                                //                        cout << "============> " << jk << " = (" << espace_detat_bis2[jk][0] << "," << espace_detat_bis2[jk][1] << ","<< espace_detat_bis2[jk][2] << ")"<< endl;
                                cout << "============> " << jk << " = (" << espace_detat_bis2[jk][0] << "," <<  espace_detat_bis2[jk][1] << "," <<espace_detat_bis2[jk][2] << ")" << endl;
                                if (espace_detat_bis2[jk][0] >0) {
                                        cout << espace_detat_bis2[jk][0] << " 1 ";
                                }
                                if (espace_detat_bis2[jk][1] - espace_detat_bis2[jk][0]>0) {
                                        cout << espace_detat_bis2[jk][1] - espace_detat_bis2[jk][0] << " 2 ";
                                }
                                if (espace_detat_bis2[jk][2] - espace_detat_bis2[jk][1]>0) {
                                        cout << espace_detat_bis2[jk][2] - espace_detat_bis2[jk][1] << " 3 ";
                                }
                                cout << endl;
                                cout << "OA: " << calcul_vitesse_OA(espace_detat_bis2[jk]) << " vs Ql " <<  vitesse_gen_gen[jk] <<  endl;
                                cout << "Energie: " << Energie_BIS[jk] << endl;
                                etat_diff.push_back(jk);
                                
                                //                }
                        }
                        //        cout << "Etat diff: " << etat_diff.size() << " => " << etat_diff << endl;
                }
                
        }
        /*************************************************************************/
        // PARTIE SIMULATION
        /*************************************************************************/
        //        cout << "================ DEBUT DE LA PARTIE SIMU ================" << endl;
        //        srand(1000);
        //        srand((uint)time(NULL));
        
        
        vector<vector<double> > sortie_gen_DP,sortie_gen_VI,sortie_gen_Qlearning;
        vector<double> sortie_simulation_DP,sortie_simulation_VI,sortie_simulation_Qlearning;
        bool dp=false,vi=false; bool tracer_courb3 =false,tracer_courbe = false;// bool dp3=true;
        vector<vector<int> > jobs_T;
        bool affichage_resultat=false;
        if (affichage_resultat)
                tracer_courb3 =true,tracer_courbe = true;
        
        bool faire_simu=false;
        if (faire_simu) {
                for (int k=0; k< sample; k++) {
                        if (k>=0)
                                affichage_resultat=false;
                        
                        if (cas_reduit) {
                                jobs_T = simulation_job_generale( res_matrix_job,  max_size, res_max_deadline, max_period, T);
                        } else {
                                jobs_T = simulation_job_generale( matrix_job,  max_size, max_deadline, max_period, T);
                        }
                        //                        if (false)
                        //                                cout << "jobs: " << jobs_T << endl;
                        // CALCUL
                        if (calcul_backward)
                                sortie_simulation_DP = simulation_general(affichage_resultat,T, max_deadline, max_size, max_speeds,max_period, espace_detat_init,sortie_backward, dp,jobs_T,tracer_courbe,res_max_deadline);
                        if (calcul_vi)
                                sortie_simulation_VI =  simulation_VI(discount_factor,affichage_resultat,T,max_deadline,max_size,max_speeds,max_period,espace_detat_init,sortie_VI, vi, jobs_T,tracer_courbe,res_max_deadline);
                        // @TODO ajouter
                        //                        if (calcul_Qlearning)
                        //                                sortie_simulation_Qlearning = simulation_Qlearning(discount_factor,affichage_resultat, T, max_deadline, max_size, max_speeds,max_period, espace_detat_bis2,vitesse_gen_gen, dp3,jobs_T,tracer_courb3,reduction_deadline,Etatvisiter);
                        // TRACER
                        if (true) {
                                if (tracer_courbe && calcul_backward)
                                        cout << "value DP : online " << sortie_simulation_DP[0] << "  OA  " << sortie_simulation_DP[1] << endl;
                                if (tracer_courbe && calcul_vi)
                                        cout << "value VI : online " << sortie_simulation_VI[0] << "  OA  " << sortie_simulation_VI[1] << endl;
                                //                                if (false) {
                                //                                        cout << "value Ql : online " << sortie_simulation_Qlearning[0] << "  OA  " << sortie_simulation_Qlearning[1] << endl;
                                //                                }
                        }
                        //@TODO TO ADD                sortie_simulation_DP3 = simulation_restreint_ktachesQlearning( T, max_deadline, max_size, max_speeds,max_period, Espace_detat_reduit_appris,vitesse_gen, dp3,jobs_T3,tracer_courb3,reduction_deadline);
                        // REINITIALISATION
                        if (calcul_backward)
                                sortie_gen_DP.push_back(sortie_simulation_DP); sortie_simulation_DP.erase(sortie_simulation_DP.begin(), sortie_simulation_DP.end());
                        if (calcul_vi)
                                sortie_gen_VI.push_back(sortie_simulation_VI); sortie_simulation_VI.erase(sortie_simulation_VI.begin(), sortie_simulation_VI.end());
                        if (calcul_Qlearning)
                                sortie_gen_Qlearning.push_back(sortie_simulation_Qlearning); sortie_simulation_Qlearning.erase(sortie_simulation_Qlearning.begin(), sortie_simulation_Qlearning.end());
                        jobs_T.erase(jobs_T.begin(), jobs_T.end());
                }
                
                /*************************************************************************/
                // PARTIE AFFICHAGE
                /*************************************************************************/
                cout << "================ AFFICHAGE RESULTATS ================" << endl;
                /*************************************************************************/
                /* affichage = 0 => affiche tout                                         */
                /* affichage = 1 => OAvsDP                                               */
                /* affichage = 2 => OAvsVI                                               */
                /* affichage = 3 => VIvsDP                                               */
                /* affichage = 4 => OAvsQlearning                                        */
                /* int_conf_index = true => affiche interval de confiance                */
                /*************************************************************************/
                int affichage = 0;
                bool int_conf_index = false;
                
                int nb_simulation_apprentissage = (int)(sortie_gen_DP[0].size());
                sortie_gen_VI = sortie_gen_DP; sortie_gen_Qlearning = sortie_gen_DP;
                
                if (calcul_Qlearning && !calcul_backward)
                        Affichage_resultat(sortie_gen_Qlearning,sortie_gen_Qlearning,sortie_gen_Qlearning, sample, T, 4, int_conf_index,nb_simulation_apprentissage);
                if (calcul_vi || calcul_backward)
                        Affichage_resultat(sortie_gen_DP,sortie_gen_VI, sortie_gen_Qlearning,sample, T, affichage, int_conf_index,nb_simulation_apprentissage);
                cout << endl;
        }
        return 0;
}

