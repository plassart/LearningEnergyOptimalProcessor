//  main.cpp
//  finite_case
//
//  Created by Stéphan on 02/05/2017.
//  Copyright © 2017 Stéphan. All rights reserved.
//

#include "parser.hpp"
#include "LearningArrival.hpp"
#include "config.hpp"

#include <algorithm>
#include <fstream>
#include <iterator>
#include <list>
#include <math.h>
#include <cmath>
#include <assert.h>
#include <iostream>
#include <functional>
#include <string>


int TestGeneral(int nb_pas_iterationt, mt19937 generator,uniform_real_distribution<double> dis,int max_size, int max_deadline, int T, int max_speeds, int max_period, map<int, vector<Job> > matrix_job, map<int, vector<Job> > res_matrix_job,int sample, int res_max_deadline,int reduction_deadline, int nb_pas_iteration,bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger,map<int,int> & listeD, map<int,int> & listeC,int TimeStepArrivalDate, vector<vector<double> > & sortie_testGeneral, vector<map<int, vector<Job> > > ResJob, vector<double> & probadiffApp, int nbSimuApprentissageProbaTransition);
int RandomisatioMatrixJobp0(map<int, vector<Job> > & matrix_job,int & max_deadline, int & max_size, int & max_viewdeadline, int & maxViewSize, mt19937 & generator,uniform_real_distribution<double> & dis, double p0, int nbJobMax);

vector<bool> QlmeilleurOA;
vector<map<int, vector<Job> > > Resultat_JobExecuter;
vector<vector<double> > EcartAvecOptimal,Resultat_sortie;
vector<double> GainMatriceProbabiliteApprise, nbreIterationMatriceProba;
vector<vector<vector<double > > > EnsSortieValueNrjParIterationProbabilite, EnsSortieValueNrjParIterationQlearning;

int main(int argc, const char * argv[]) {
    
    if (argv[1] == NULL) {
        std::cout<<"Erreur : il n'y a pas de nom de fichier passé en paramètre"<<std::endl;
        return 1;
    }
    string test_file = argv[1];
    
    HashParam M = init_hash_map (test_file.c_str());
    int T, sample, max_speeds, reduction_deadline; // nb_pas_Qlearning;
    vector<int> * offset, * period, * size, * deadline;
    vector<double> * arrival_rate;
    set_from_map (M, "maturity", T);
    set_from_map (M, "sample", sample);
    set_from_map (M, "maximal speeds processor", max_speeds);
    set_from_map (M, "maximal deadline reduction", reduction_deadline);

    set_from_map (M, "offset", &offset);
    set_from_map (M, "deadline", &deadline);
    set_from_map (M, "period", &period);
    set_from_map (M, "size", &size);
    set_from_map (M, "arrival rate", &arrival_rate);
    
    map<int,vector<int> > JobsList;
    map<int,int> ReduceDeadlineInteger,ReduceSizeInteger,listeD,listeC;
    bool trace = false;
    int TimeStepArrivalDate=1;//=1;

    int max_deadline = *max_element((*deadline).begin(), (*deadline).end()); // Recuperer max_deadline
    int max_size = *max_element((*size).begin(),(*size).end()); // Recuperer max_size
    int max_period = *max_element((*period).begin(), (*period).end());
    map<int, vector<Job> > matrix_job; // Map clé: offset et vector<vector<int> > : taille (nombre de tache de même offset),deadline, arrival rate
    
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
        if (!(reste_ens_job.empty() && ens_job.empty()))
            return 1;
    }
        
    vector<int> nbSimuApprentissageProbaTransition = {100000}; // cas impact du nbre de jobs et impact de p0
    int graine = 0; // 123 et 10 et 1
    double p0 = 0.01; //0.01; // probabilité que aucun job narrive, 1-p0 = somme des probas des jobs tiré aléatoirement
    int nbSetJobsSimuAvtNok = 2000;
    int nbJobMax = 5;
    // @TODO decommenter pour avoir les fichiers de sortie
    //    string file_name = "../output_files/donneesR_learningPAndOvercost_p0_" + std::to_string(p0) + "_nbSetJob_" + std::to_string(nbSetJobsSimuAvtNok) + "_NbJobMax_" + std::to_string(nbJobMax) + "discount0.90_NewRandomFunction.txt";
    //    const char* filename = file_name.c_str();
    //
    //    std::ofstream viderFichier(filename, std::ios::trunc);
    //    viderFichier.close();
    //    ofstream fichierPrR(filename, ios::app);
      
    for (int nbSimuAppPt = 0; nbSimuAppPt < nbSimuApprentissageProbaTransition.size(); nbSimuAppPt++) {
        cout << " NbreSimuApp : " << nbSimuApprentissageProbaTransition[nbSimuAppPt] << endl;
        
        map<int, vector<Job> > res_matrix_job;
        vector<vector<int> > proba_matrix, etat;
        vector<int> init; init.push_back(0);
        for (int i=0; i<reduction_deadline;i++)
            etat.push_back(init);
        for (int i=0; i<max_size*max_deadline;i++)
            proba_matrix.push_back(init);
        int res_max_deadline = max_deadline;
        // générateur de MersenneTwister
        mt19937 generator(graine);
        // distribution uniforme entre 0 et 1
        uniform_real_distribution<double> dis(0.0, 1.0);

        vector<int> nb_pas_iteration_tests(nbSetJobsSimuAvtNok,0); //100 //5,10,20,50,100,200,300,500,1000 // Nbre de set de jobs simuler, mqis seul une petite partie pourra etre admissible

        vector<map<int, vector<Job> > > ResJob;
        vector<double> ResMaxDeadline, ResMaxSize;

        for (int nb_pas_iterationt = 0; nb_pas_iterationt < nb_pas_iteration_tests.size(); nb_pas_iterationt++) {
            matrix_job.erase(matrix_job.begin(), matrix_job.end());
            int maxViewDeadline = 1, maxViewSize = 1;
            RandomisatioMatrixJobp0(matrix_job, max_deadline, max_size, maxViewDeadline, maxViewSize, generator, dis, p0, nbJobMax);
            if (maxViewDeadline==2 && maxViewSize>=2) {
                ResJob.push_back(matrix_job);
                ResMaxDeadline.push_back(max_deadline);
                ResMaxSize.push_back(max_size);
            }
        }
        vector<vector<double> > sortie_testGeneral;
        vector<double> probadiffApp;
  
        for (int nb_pas_iterationt = 0; nb_pas_iterationt < ResJob.size(); nb_pas_iterationt++) {
            TestGeneral(nb_pas_iterationt,generator,dis, ResMaxSize[nb_pas_iterationt],  ResMaxDeadline[nb_pas_iterationt], T,  max_speeds, max_period,  ResJob[nb_pas_iterationt], res_matrix_job, sample,  res_max_deadline, reduction_deadline,nb_pas_iteration_tests[nb_pas_iterationt],trace,JobsList,ReduceDeadlineInteger,ReduceSizeInteger,listeD,listeC,TimeStepArrivalDate,sortie_testGeneral, ResJob, probadiffApp, nbSimuApprentissageProbaTransition[nbSimuAppPt]);
        }
        
        // @TODO decommenter pour avoir les fichiers de sortie
        //        // Convergence de Pt
        //        fichierPrR << "ecartPlearnPstar" << nbSimuApprentissageProbaTransition[nbSimuAppPt] << "<-c(";
        //        for (size_t i = 0; i < probadiffApp.size(); i ++) {
        //            if (i!=(probadiffApp.size()-1)) {
        //                fichierPrR << std::fixed << std::setprecision(8) << probadiffApp[i] << ",";
        //            } else {
        //                fichierPrR << std::fixed << std::setprecision(8) << probadiffApp[i] << ");" << endl;;
        //            }
        //        }
        //        // Overcost OA vs PtLearning
        //        // sortie_testGeneral = [vitesseMDP, vitesseOA, (coutMDP, coutOA, pctdiff),vitesseOPT,(coutMDPOPT, coutMDP, pctdiff)]
        //
        //        fichierPrR << "overcostOAvsPl" << nbSimuApprentissageProbaTransition[nbSimuAppPt] << "<-c(";
        //        double somme = 0;
        //        for (size_t i = 2; i < sortie_testGeneral.size(); i += 5) {
        //            if (i < (sortie_testGeneral.size()-5)) {
        //                fichierPrR << std::fixed << std::setprecision(2) << sortie_testGeneral[i][2] << ",";
        //            } else {
        //                fichierPrR << std::fixed << std::setprecision(2) << sortie_testGeneral[i][2] << ");" << endl;
        //            }
        //            somme += sortie_testGeneral[i][2];
        //        }
        //        fichierPrR << "# pct moyen pour " << ResJob.size() << " itérations : " << (double)somme/(double)ResJob.size() << " %" << endl;
        //        fichierPrR << "graine = " << graine << endl;
        //
        //        fichierPrR << "overcostPlvsOPT" << nbSimuApprentissageProbaTransition[nbSimuAppPt] << "<-c(";
        //        double sommePlvsOPT = 0;
        //        for (size_t i = 4; i < sortie_testGeneral.size(); i += 5) {
        //            if (i < (sortie_testGeneral.size()-5)) {
        //                fichierPrR << std::fixed << std::setprecision(2) << sortie_testGeneral[i][1] << ",";
        //            } else {
        //                fichierPrR << std::fixed << std::setprecision(2) << sortie_testGeneral[i][1] << ");" << endl;
        //            }
        //            sommePlvsOPT += sortie_testGeneral[i][1];
        //        }
        //        fichierPrR << "# pct moyen pour " << ResJob.size() << " itérations : " << (double)sommePlvsOPT/(double)ResJob.size() << " %" << endl;
        //        fichierPrR << "graine = " << graine << endl;
    }
    // @TODO decommenter pour avoir les fichiers de sortie
    //    fichierPrR.close();
    //
    //    cout << "source(\"" << filename << "\")" << endl;
    destruction_hashparam(M);
    return 0;
}

std::vector<double> generate_probabilities(int n, mt19937 & generator, uniform_real_distribution<double> & dis, double p0) {
    std::exponential_distribution<> exp_dist(1.0);

    std::vector<double> y(n);
    for (int i = 0; i < n; ++i) {
        y[i] = exp_dist(generator);
    }

    double S = std::accumulate(y.begin(), y.end(), 0.0);
    double scale = (1.0 - p0 * (n + 1));

    std::vector<double> x(n);
    for (int i = 0; i < n; ++i) {
        x[i] = p0 + scale * (y[i] / S);
    }

    return x;
}

int RandomisatioMatrixJobp0(map<int, vector<Job> > & matrix_job, int & max_deadline, int & max_size, int & max_viewdeadline, int & maxViewSize, mt19937 & generator, uniform_real_distribution<double> & dis, double p0, int nbJobMax) {
    Job job_test;
    vector<Job> ens_job, reste_ens_job;
    map<int,vector<Job> >::iterator it;
    
    // Aleatoire entre 1 et 3 jobs
    int min_jobsnb = 1, max_jobsnb = nbJobMax; // Avant cest 2
    
    int borneMinDeadline = 1, borneMinSize = 1;
    matrix_job.erase(matrix_job.begin(), matrix_job.end());
        
    std::uniform_int_distribution<int> dist_jobs(min_jobsnb, max_jobsnb);
    std::uniform_real_distribution<double> dist_real(0.0, 1.0);
    int nbre_jobs = dist_jobs(generator);

    // New version with p0, create all probability such that the sum is p0
    std::vector<double> probs = generate_probabilities(nbre_jobs, generator, dis, p0);
    
    // parcous l'ensmble des probability et on leur associe uen taille et une deadline
    for (double p : probs) {
        job_test.period = 1;
        job_test.arrival_rate = p;
        
        std::uniform_int_distribution<int> dist_deadline(borneMinDeadline, max_deadline);
        std::uniform_int_distribution<int> dist_size(borneMinSize, max_size);
        
        job_test.deadline = dist_deadline(generator);
        job_test.taille = dist_size(generator);
        
        matrix_job[0].push_back(job_test);
        
        max_deadline = max(max_deadline, job_test.deadline);
        max_viewdeadline = max(max_viewdeadline, job_test.deadline);
        max_size = max(max_size, job_test.taille);
        maxViewSize = max(maxViewSize, job_test.taille);
    }
    return 0;
}

int TestGeneral(int nb_pas_iterationt, mt19937 generator,uniform_real_distribution<double> dis, int max_size, int max_deadline, int T, int max_speeds, int max_period, map<int, vector<Job> > matrix_job, map<int, vector<Job> > res_matrix_job,int sample, int res_max_deadline,int reduction_deadline, int nb_pas_iteration,bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger,map<int,int> & listeD, map<int,int> & listeC,int TimeStepArrivalDate, vector<vector<double> > & sortie_testGeneral, vector<map<int, vector<Job> > > ResJob,vector<double> & probadiffApp, int nbSimuApprentissageProbaTransition){
    
    vector<vector<double> > espace_detat_bis, espace_detat_init;
    espace_detat_init = creation_espace_detat(max_size,max_deadline,espace_detat_bis);
    
    double discount_factor = 0.90; // changement de 0.90 a 0.99

    vector<vector<vector<double> > > sortie_backward, sortie_VI;
    vector<vector<double> > Matrice_transition_gen;
    vector<int> vitesse_gen_gen,Etatvisiter;
    vector<vector<int> > espace_detat_bis2, espace_detat_init2,Espace_detat_reduit_appris_gen;
    espace_detat_init2 = creation_espace_detat(max_size,max_deadline,espace_detat_bis2);
    
    // Création de l'ensemble de vitesses utilisé
    vector<int> EnsembleVitesses;
    for (int i=0; i<max_speeds; i++)
        EnsembleVitesses.push_back(i);
    
    unordered_map<size_t,int> Vitesse_TableHachage;
    unordered_map<size_t,vector<int> > Etat_TableHachage;
    vector<vector<double> > ConvergenceRate, SortieValueNrjParIterationProbabilite,SortieValueNrjParIterationQlearning;
    // <======== Apprentissage de la matrice de Proba ========>
    vector<vector<int> > EspaceEtat_MatrixProba;
    vector<int> VitesseGen_MatrixProb;
    double epsilonProba_VI = 0.001, epsilon_Proba = 0.001;
    int nbSimu = nbSimuApprentissageProbaTransition;// nb_simulation_apprentissage = nbSimu;
    
    // Cas Apprentissage avec P(a) et discount=1
    unordered_map<size_t,vector<int> > EspaceEtatHash; // size_t
    unordered_map<size_t,double> ValueHash, SpeedHash,VitApp;
    vector<double> ValueInt, SpeedInt, VitAppInt;
    vector<vector<int> > espaceInt, EspaceEtatHashOPT;
    vector<double> ValueHashOPT, SpeedHashOPT;
    
    vector<vector<double> > sortie_ProbaJobArrivalEtHash;
    Apprentissage_Matrice_proba_Justearrive(generator,dis,nbSimu,espace_detat_init,discount_factor,max_period,max_size,max_deadline,max_speeds,matrix_job,espaceInt,ValueInt, SpeedInt, EspaceEtatHashOPT, ValueHashOPT, SpeedHashOPT,  VitAppInt,epsilon_Proba,epsilonProba_VI,trace,JobsList,ReduceDeadlineInteger,ReduceSizeInteger,TimeStepArrivalDate,ResJob,probadiffApp);
    
    int AppLength=100;
    
    if (!trace) {
        listeC.clear();
        for (int iC=0; iC<=max(max_size, max_speeds); iC++)
            listeC[iC]=iC;
        listeD.clear();
        for (int iD=1; iD<=max_deadline; iD++)
            listeD[iD]=iD;
    }
    vector<vector<double> > sortie; // sortie = vecteur de vecteur de sortie [vitesse_MDP, vitesse_OA]
    // vecteur de sortie = (vitesse, vitesseOA,cout_politiquesOAEtOnline [cout_MDP_Online,cout_OA_Online,OAvsOnline])
    sortie = RealAlgoSimuVitAppHash(generator,dis,matrix_job,espaceInt,espace_detat_init,AppLength,max_deadline,max_period,max_speeds,SpeedInt,sortie_VI,trace,JobsList,ReduceDeadlineInteger,ReduceSizeInteger,listeD,listeC,TimeStepArrivalDate,EspaceEtatHashOPT,ValueHashOPT,SpeedHashOPT, discount_factor);
    
    sortie_testGeneral.push_back(sortie[0]); // vitesse MDP learned
    sortie_testGeneral.push_back(sortie[1]); // vitesse OA
    sortie_testGeneral.push_back(sortie[2]); // OAvsMDPlearned
    sortie_testGeneral.push_back(sortie[3]); // vitesse MDP optimal
    sortie_testGeneral.push_back(sortie[4]); // MDPlearnedvsMDPOPT
    
    return 1;
}
