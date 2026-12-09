//
//  LearningArrival.cpp
//  finite_case
//
//  Created by Stéphan on 26/05/2020.
//  Copyright © 2020 Stéphan. All rights reserved.
//

#include "LearningArrival.hpp"
#include "parserTraces.hpp"
#include "config.hpp" 

bool operator==(const Job& a, const Job& b) {
    return a.taille == b.taille && a.deadline == b.deadline;
}

/************************************************************************/
/*** semi-norm: Span = Max-Min de la différence entre deux itérations ***/
/************************************************************************/
//double spanProbaMatrix(unordered_map<size_t, double> & Energie_MatrixProba, unordered_map<size_t, double> & Energie_MatrixProbaPREC,double epsilonProba_VI) {
//    vector<double> MaxMin;
//    //    double max_somme=0,min_somme=0;
//    for (unordered_map<size_t, double>::iterator it = Energie_MatrixProba.begin(); it != Energie_MatrixProba.end(); it++) {
//        //                max_somme = max(it->second-Energie_MatrixProbaPREC[it->first], max_somme);
//        //                min_somme = min(it->second-Energie_MatrixProbaPREC[it->first], min_somme);
//        MaxMin.push_back(it->second-Energie_MatrixProbaPREC[it->first]);
//    }
//    //        for (int i=0; i<a.size(); i++) {
//    //                max_somme=0; min_somme=0;
//    //                for (int j=0; j<a[i].size(); j++) {
//    //                        max_somme = max(a[i][j], max_somme); min_somme = min(a[i][j], min_somme);
//    //                }
//    //                MaxVect.push_back(max_somme); MinVect.push_back(min_somme);
//    //        }
//    //    cout << "MaxMin: " << MaxMin << endl;
//    double span_value = *max_element(MaxMin.begin(), MaxMin.end()) - *min_element(MaxMin.begin(), MaxMin.end());
//    // cout << "span_value: " << span_value << " max => " <<  *max_element(MaxMin.begin(), MaxMin.end()) << " et " << *min_element(MaxMin.begin(), MaxMin.end()) << endl;
//    epsilonProba_VI = span_value;
//    return span_value;
//}
double spanProbaMatrix(vector<double> & Energie_MatrixProba, vector<double> & Energie_MatrixProbaPREC,double epsilonProba_VI) {
    vector<double> MaxMin;
    //    double max_somme=0,min_somme=0;
    for (vector<double>::iterator it = Energie_MatrixProba.begin(); it != Energie_MatrixProba.end(); it++) {
        //                max_somme = max(it->second-Energie_MatrixProbaPREC[it->first], max_somme);
        //                min_somme = min(it->second-Energie_MatrixProbaPREC[it->first], min_somme);
        MaxMin.push_back((*it)-Energie_MatrixProbaPREC[(int)distance(Energie_MatrixProba.begin(), it)]);
    }
    //        for (int i=0; i<a.size(); i++) {
    //                max_somme=0; min_somme=0;
    //                for (int j=0; j<a[i].size(); j++) {
    //                        max_somme = max(a[i][j], max_somme); min_somme = min(a[i][j], min_somme);
    //                }
    //                MaxVect.push_back(max_somme); MinVect.push_back(min_somme);
    //        }
    //    cout << "MaxMin: " << MaxMin << endl;
    double span_value = *max_element(MaxMin.begin(), MaxMin.end()) - *min_element(MaxMin.begin(), MaxMin.end());
    // cout << "span_value: " << span_value << " max => " <<  *max_element(MaxMin.begin(), MaxMin.end()) << " et " << *min_element(MaxMin.begin(), MaxMin.end()) << endl;
    epsilonProba_VI = span_value;
    return span_value;
}

// Vérification at each t and \forall x \in X, |Et+1(x) - Et(x)| < \epsilon
bool comparaison_boucle_ProbaMatrix(unordered_map<size_t, double> & Energie_MatrixProba, unordered_map<size_t, double> & Energie_MatrixProbaPREC,double epsilonProba_VI) {
    for (unordered_map<size_t, double>::iterator it_compare = Energie_MatrixProba.begin(); it_compare != Energie_MatrixProba.end(); it_compare++) {
        if (abs(it_compare->second - Energie_MatrixProbaPREC[it_compare->first]) > epsilonProba_VI)
            return false;
    }
    return true;
}

// Applique la vitessecourante à l'ensemble des jobs présent EcheanceTailleX
// INPUT : EcheanceTailleMDP composé de (deadline,taille)
int ApplicationVitesse(bool trace, vector<vector<int> > & EcheanceTailleMDP,double vitessecourante, map<int,int> listeC, map<int,int> listeD) {
    // Applicationde la vitesseMDP
    int vitesseReal=0;
    if (listeD.size()>0)
        vitesseReal = vitessecourante*listeC.begin()->second;// ceil(listeC[vitessecourante]/(double)listeD[1]); // @TODO passer à la vrai valeur
    if (!trace) {
        vitesseReal = vitessecourante;
    }
    for (int iMDP=0; iMDP<EcheanceTailleMDP.size(); iMDP++) {
        // 1 car on n'analyse que les tailles
        for (int iMDPi=1;iMDPi<EcheanceTailleMDP[iMDP].size(); iMDPi++) {
            if (EcheanceTailleMDP[iMDP][iMDPi] - vitesseReal<=0) {
                vitesseReal-=EcheanceTailleMDP[iMDP][iMDPi];
                EcheanceTailleMDP[iMDP].erase(EcheanceTailleMDP[iMDP].begin()+iMDPi); // Attention à la position du pointeur
                if (EcheanceTailleMDP[iMDP].size()>1) {
                    iMDPi--; // taille en moins
                } else {
                    EcheanceTailleMDP.erase(EcheanceTailleMDP.begin()+iMDP);
                    iMDP--; // deadline en moins passage à la deadline suivante
                    break;
                }
            } else {
                EcheanceTailleMDP[iMDP][iMDPi]-=vitesseReal;
                vitesseReal=0;
                break;
            }
        }
        if (vitesseReal<=0)
            break;
    }
    // Enleve les vecteurs qui ont qu'un élément (deadline sans taille associée)
    for (int iMDP=0; iMDP<EcheanceTailleMDP.size(); iMDP++) {
        if (EcheanceTailleMDP[iMDP].size()<2) {
            EcheanceTailleMDP.erase(EcheanceTailleMDP.begin()+iMDP+1); // Attention à la position du pointeur
            iMDP--;
        }
    }
    return 0;
}
// Shift l'espace d'etat d'un unité pour les deadlines, et ajout du nouveau job à l'ensemble des jobs présent EcheanceTailleX
// INPUT : EcheanceTailleMDP composé de (deadline,taille)
int ShiftAjout(vector<vector<int> > & EcheanceTailleMDP,int taille,int deadline) {
    for (int i=0;i<EcheanceTailleMDP.size(); i++) {
        if (EcheanceTailleMDP[i][0] != 0) {
            EcheanceTailleMDP[i][0] -= 1;
        } else {
            EcheanceTailleMDP.erase(EcheanceTailleMDP.begin()+i);
            i--;
        }
    }
    // Rajout du nouveau job si il est present
    if (taille!=0) {
        int lim = 0;
        // deadline plus petite
        if (!(EcheanceTailleMDP.empty()) && deadline < EcheanceTailleMDP[0][0]) {
            vector<int> Add(1,deadline); Add.push_back(taille);
            EcheanceTailleMDP.insert(EcheanceTailleMDP.begin(),Add);
        } else {
            for (int iMDP=0;iMDP<EcheanceTailleMDP.size(); iMDP++) {
                // deadline égal
                if (EcheanceTailleMDP[iMDP][0] == deadline) {
                    EcheanceTailleMDP[iMDP].push_back(taille);
                    break;
                }
                // deadline plus grande, la placer en bonne position
                if (lim < deadline && ((iMDP == (EcheanceTailleMDP.size())-1) || (deadline < EcheanceTailleMDP[iMDP+1][0]))) {
                    vector<int> Add(1,deadline); Add.push_back(taille);
                    EcheanceTailleMDP.insert(EcheanceTailleMDP.begin()+iMDP+1,Add);
                    break;
                }
                lim = EcheanceTailleMDP[iMDP+1][0];
            }
        }
        if (EcheanceTailleMDP.empty()) {
            if (taille!=0) {
                vector<int> Add(1,deadline); Add.push_back(taille);
                EcheanceTailleMDP.push_back(Add);
            }
        }
    }
    return 0;
}
// Cas multiJob
// Shift l'espace d'etat d'un unité pour les deadlines, et ajout du nouveau job à l'ensemble des jobs présent EcheanceTailleX
// INPUT : EcheanceTailleMDP composé de (deadline,taille)
int ShiftAjoutMultiJob(vector<vector<int> > & EcheanceTailleMDP,vector<vector<int> > & job_arrive, map<int,int> listeD) {
    for (int i=0;i<EcheanceTailleMDP.size(); i++) {
        if (EcheanceTailleMDP[i][0] != 0) {
            EcheanceTailleMDP[i][0] -= listeD[1];
        } else {
            EcheanceTailleMDP.erase(EcheanceTailleMDP.begin()+i);
            i--;
        }
    }
    // Rajout du nouveau job si il est present
    for (int j=0; j<job_arrive.size(); j++) {
        int taille = job_arrive[j][0]; int deadline = job_arrive[j][1];
        if (taille!=0) {
            int lim = 0;
            // deadline plus petite
            if (!(EcheanceTailleMDP.empty()) && deadline < EcheanceTailleMDP[0][0]) {
                vector<int> Add(1,deadline); Add.push_back(taille);
                EcheanceTailleMDP.insert(EcheanceTailleMDP.begin(),Add);
            } else {
                for (int iMDP=0;iMDP<EcheanceTailleMDP.size(); iMDP++) {
                    // deadline égal
                    if (EcheanceTailleMDP[iMDP][0] == deadline) {
                        EcheanceTailleMDP[iMDP].push_back(taille);
                        break;
                    }
                    // deadline plus grande, la placer en bonne position
                    if (lim < deadline && ((iMDP == (EcheanceTailleMDP.size())-1) || (deadline < EcheanceTailleMDP[iMDP+1][0]))) {
                        vector<int> Add(1,deadline); Add.push_back(taille);
                        EcheanceTailleMDP.insert(EcheanceTailleMDP.begin()+iMDP+1,Add);
                        break;
                    }
                    lim = EcheanceTailleMDP[iMDP+1][0];
                }
            }
            if (EcheanceTailleMDP.empty()) {
                if (taille!=0) {
                    vector<int> Add(1,deadline); Add.push_back(taille);
                    EcheanceTailleMDP.push_back(Add);
                }
            }
        }
    }
    return 0;
}
// Calcul Etat suivant MDP
int CalculEtatMDP(vector<vector<int> > & EcheanceTailleMDP,map<int,int> & listeD, map<int,int> & listeC, int maxD, vector<int> & EtatMDP) {
    vector<vector<int> > EcheanceTailleMDPReduce,EcheanceTailleMDPReduceInter;
    // (c,d) => (creduce, dreduce)
    EcheanceTailleMDPReduce=EcheanceTailleMDP;
    for (int iMDP=0; iMDP<EcheanceTailleMDP.size(); iMDP++) {
        int minid = 0;
        bool test = false;
        for (int ii=0; ii<listeD.size(); ii++) {
            if (minid <= EcheanceTailleMDP[iMDP][0]  && EcheanceTailleMDP[iMDP][0] < listeD[ii+1]) {
                EcheanceTailleMDPReduce[iMDP][0] = ii;
                test  = true;
                break;
            }
            minid = listeD[ii+1];
        }
        if (!test)
            EcheanceTailleMDPReduce[iMDP][0] = (int)listeD.size();
        
        for (int iext=1;iext<EcheanceTailleMDP[iMDP].size(); iext++) {
            int minic = 0;
            for (int ii=0; ii<listeC.size(); ii++) {
                if (minic < EcheanceTailleMDP[iMDP][iext]  && EcheanceTailleMDP[iMDP][iext] <= listeC[ii+1]) {
                    EcheanceTailleMDPReduce[iMDP][iext] = ii+1;
                    break;
                }
                minic = listeC[ii+1];
            }
        }
    }
    // Gather identical D -> associate C
    int currentD=0,pos=-1;
    EcheanceTailleMDPReduceInter.clear();
    for (int iMDP=0; iMDP<EcheanceTailleMDPReduce.size(); iMDP++) {
        if (currentD != EcheanceTailleMDPReduce[iMDP][0]) {
            vector<int> add(EcheanceTailleMDPReduce[iMDP].begin(),EcheanceTailleMDPReduce[iMDP].end());
            EcheanceTailleMDPReduceInter.push_back(add);
            currentD = EcheanceTailleMDPReduce[iMDP][0];
            pos++;
        } else {
            EcheanceTailleMDPReduceInter[pos].insert(EcheanceTailleMDPReduceInter[pos].end(),EcheanceTailleMDPReduce[iMDP].begin(),EcheanceTailleMDPReduce[iMDP].end());
        }
    }
    // (creduce,dreduce) => state sous forme d'escalier
    vector<int> stateMDP(maxD,0); // @DONE reduction de l'escalier dun pas
    int somme=0;
    for (int iMDP=0; iMDP<EcheanceTailleMDPReduceInter.size(); iMDP++) {
        for (int is=1;is<EcheanceTailleMDPReduceInter[iMDP].size(); is++)
        somme+=EcheanceTailleMDPReduceInter[iMDP][is];
        stateMDP[EcheanceTailleMDPReduceInter[iMDP][0]-1]=somme;
    }
    // Etude des echeances non analysees et actualisation des valeurs des plats avant les sauts.
    for (int i=1; i<stateMDP.size(); i++) {
        if (stateMDP[i]==0)
            stateMDP[i]=stateMDP[i-1];
    }
    EtatMDP=stateMDP;
    return 0;
}
// Calcul Etat suivant OA; taille de l'etat peut être inférieur à \Delta car seul compte la pente maximale, donc le dernier plateau n'est pas pris en compte
int CalculEtatOA(vector<vector<int> > & EcheanceTailleOA,map<int,int> & listeD, map<int,int> & listeC, int maxD, vector<int> & EtatOA) {
    //    // EtatOA sous forme d'escalier
    //    int size=0;
    //    if (EcheanceTailleOA.size()>0) {
    //        // deadline maximale courante
    //        size = EcheanceTailleOA[EcheanceTailleOA.size()-1][0];
    //    }
    //    vector<int> stateOA(size,0);
    //    int somme=0;
    //    for (int iOA=0; iOA<EcheanceTailleOA.size(); iOA++) {
    //        for (int is=1;is<EcheanceTailleOA[iOA].size(); is++)
    //            somme+=EcheanceTailleOA[iOA][is];
    //        stateOA[EcheanceTailleOA[iOA][0]-1]=somme;
    //    }
    //    if (stateOA.empty())
    //        stateOA={0,0,0};
    //    // Etude des echeances non analysees et actualisation des valeurs des plats avant les sauts.
    //    cout << "3" << endl;
    //    for (int i=1; i<=stateOA.size(); i++) {
    //        if (stateOA[i]==0)
    //            stateOA[i]=stateOA[i-1];
    //    }
    //    EtatOA = stateOA;
    //    cout << "4" << endl;
    vector<vector<int> > EcheanceTailleOAReduce,EcheanceTailleOAReduceInter;
    // (c,d) => (c, dreduce), se ramène à la taille \Delta
    EcheanceTailleOAReduce=EcheanceTailleOA;
    for (int iMDP=0; iMDP<EcheanceTailleOA.size(); iMDP++) {
        int minid = 0;
        bool test = false;
        for (int ii=0; ii<listeD.size(); ii++) {
            if (minid <= EcheanceTailleOA[iMDP][0]  && EcheanceTailleOA[iMDP][0] < listeD[ii+1]) {
                EcheanceTailleOAReduce[iMDP][0] = ii;
                test  = true;
                break;
            }
            minid = listeD[ii+1];
        }
        if (!test)
            EcheanceTailleOAReduce[iMDP][0] = (int)listeD.size();
    }
    // Gather identical D -> associate C
    int currentD=0,pos=-1;
    EcheanceTailleOAReduceInter.clear();
    for (int iMDP=0; iMDP<EcheanceTailleOAReduce.size(); iMDP++) {
        if (currentD != EcheanceTailleOAReduce[iMDP][0]) {
            vector<int> add(EcheanceTailleOAReduce[iMDP].begin(),EcheanceTailleOAReduce[iMDP].end());
            EcheanceTailleOAReduceInter.push_back(add);
            currentD = EcheanceTailleOAReduce[iMDP][0];
            pos++;
        } else {
            EcheanceTailleOAReduceInter[pos].insert(EcheanceTailleOAReduceInter[pos].end(),EcheanceTailleOAReduce[iMDP].begin(),EcheanceTailleOAReduce[iMDP].end());
        }
    }
    // (c,dreduce) => state sous forme d'escalier
    vector<int> stateOA(maxD,0);
    int somme2=0;
    for (int iMDP=0; iMDP<EcheanceTailleOAReduceInter.size(); iMDP++) {
        for (int is=1;is<EcheanceTailleOAReduceInter[iMDP].size(); is++)
        somme2+=EcheanceTailleOAReduceInter[iMDP][is];
        stateOA[EcheanceTailleOAReduceInter[iMDP][0]-1]=somme2;
    }
    // Etude des echeances non analysees et actualisation des valeurs des plats avant les sauts.
    for (int i=1; i<stateOA.size(); i++) {
        if (stateOA[i]==0)
            stateOA[i]=stateOA[i-1];
    }
    if (stateOA.empty())
        stateOA={0,0,0};
    EtatOA=stateOA;
    return 0;
}

// Traces, Simulation à partir de Choixvitesse[etatReduit]=vitesse, Applique OA et MDP sur la vrai trace
vector<vector<double> > RealAlgoSimuVitAppHash(mt19937 generator,uniform_real_distribution<double> dis, map<int,vector<Job> > & matrix_job, vector<vector<int> > & espace_detat_init, vector<vector<double> > & espaceVI, int T,int maxD,int maxP,int maxS,vector<double> & choixVitesse, vector<vector<vector<double> > > & sortie_VI, bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger,map<int,int> & listeD, map<int,int> & listeC, int TimeStepArrivalDate, vector<vector<int> > & EspaceEtatHashOPT, vector<double> & ValueHashOPT, vector<double> & SpeedHashOPT, double discount_factor) {

    int vitessecouranteMDP,vitessecouranteOA, vitessecouranteMDPOPT, vitessecouranteQlearning; //int fin = T-max_deadline;

    vector<double> proba,d_value(maxD,0),vitesse_OA,vitesse,vitesse_MDPOPT,nvel_etat,nvel_etat_res,nvel_etat_OA;
    //    vector<double>::iterator it;
    //    vector<vector<int> >::iterator it2; //it_OA
    vector<int> SizeRealJobsOA,SizeRealJobs,DeadlineJobs,DeadlineJobsOA,JobArrive;
    vector<vector<int> > EcheanceTailleMDP,EcheanceTailleMDPReduce,EcheanceTailleMDPReduceInter,EcheanceTailleOA, EcheanceTailleMDPOPT,EcheanceTailleQlearning; // (Echeance,Tailles)
    vector<vector<int> > job_arrive, output;
    double totvitesseOA=0,totvitesseMDP=0,totvitesseMDPOPT=0,totvitesseQlearning=0;
    double cout_OA_Online=0, cout_MDP_Online=0, cout_MDPOPT_Online=0, cout_Qlearning_Online=0;
    
    double ratelearningtime = (double)30/100;
    
//    int DebApresLearning=0,simu=100000;
    int DebApresLearning=0,simu=10000000;
    if (trace) {
        DebApresLearning = JobsList.begin()->first + ceil((max_map_element(JobsList)->first - min_map_element(JobsList)->first)*ratelearningtime);
        simu = max_map_element(JobsList)->first;
    }
    int ct,dt;
    
    // initialisation du Qlearning
    vector<vector<double> > QlearningValue(espace_detat_init.size(), vector<double>(maxS)); // matrice de Qlearning
    int indexQlearningprec = 0;
    
    //@TODO mettre le cas multiJob, avec traces
    for (int i=0;i<simu; i++) {
        // Cas multijob avec traces.
        job_arrive.clear();
        // Parcours la liste de jobs pour entre deux pas de temps entier
        if (!trace) {
            // Les jobs sans trace sont contigues
            output = simulation_job_generale_mersennetwister(generator,dis, matrix_job, maxS, maxD,maxP,1);
            ct=output[0][0]; dt=output[1][0];
            JobArrive = {ct,dt};
            job_arrive.push_back(JobArrive);
        } else {
            //            // Les jobs sont eloignes les uns des autres dues au timestep
            //            for (int j=0; j<(double)TimeStepArrivalDate; j++) {
            //                if (JobsList.find(j+i+DebApresLearning) != JobsList.end()) {
            //                    // Cas arrivée on récupére son c et d
            //                    if (JobsList[j+i+DebApresLearning].empty())
            //                        cout << "PB" << endl;
            //                    assert(!(JobsList[j+i+DebApresLearning].empty()));
            //                    ct = JobsList[j+i+DebApresLearning][1]; // ReduceSizeInteger
            //                    dt = JobsList[j+i+DebApresLearning][2];
            //                    JobArrive = {ct,dt};
            //                    job_arrive.push_back(JobArrive);
            //                    cout << i << " => (" << ct << "," << dt << ")" << endl;
            //                }
            //            }
            //            if (job_arrive.empty()) {
            //                JobArrive = {0,0};
            //                job_arrive.push_back(JobArrive);
            //            }
        }
        
        // CAS MDP, shift 1 for deadlines, add new job
        // ShiftAjout(EcheanceTailleMDP,taille,deadline);
        ShiftAjoutMultiJob(EcheanceTailleMDP,job_arrive,listeD);

        // Gather identical D -> associate C // (c,d) => (creduce, dreduce) // (creduce,dreduce) => state sous forme d'escalier
        vector<int> EtatMDP;
        CalculEtatMDP(EcheanceTailleMDP,listeD,listeC,maxD, EtatMDP);

        // Recherche de la position de letat en fonction du nouvel etat considéré
        //        it2 = espace_detat_init.find(boost::hash_value(EtatMDP));//boost::hash_value
        //        it2 = espace_detat_init.find(espace_detat_init.begin(),espace_detat_init.end(),EtatMDP);//boost::hash_value
        int index = 0; bool vue = 0;
        for (vector<vector<int> >::iterator itesp = espace_detat_init.begin(); itesp != espace_detat_init.end(); itesp++) {
            if (*itesp == EtatMDP) {
                index = (int)distance(espace_detat_init.begin(), itesp);
                vue = 1;
                break;
            }
        }
        if (!vue) { // cas etat non vu lors de l'apprentissage, dans ce cas par défaut on prend vOA
            vitessecouranteMDP = calcul_vitesse_OA(EtatMDP);
        } else { // cas etat vu dans lapprentissage on prend la vitesse apprise.
            //            vitessecouranteMDP = choixVitesse[boost::hash_value(EtatMDP)];//boost::hash_value
            vitessecouranteMDP = choixVitesse[index];
        }
        vitesse.push_back(vitessecouranteMDP);
        ApplicationVitesse(trace,EcheanceTailleMDP,vitessecouranteMDP,listeC,listeD);
        
        // CAS OA, shift 1 for deadlines, add new job
        // ShiftAjout(EcheanceTailleOA,taille,deadline);
        ShiftAjoutMultiJob(EcheanceTailleOA,job_arrive,listeD);
        
        vector<int> EtatOA;
        CalculEtatOA(EcheanceTailleOA,listeD,listeC,maxD,EtatOA);
                
        vitessecouranteOA = calcul_vitesse_OAtrace(trace,EtatOA,listeC);
        ApplicationVitesse(trace,EcheanceTailleOA,vitessecouranteOA,listeC,listeD);
        vitesse_OA.push_back(vitessecouranteOA);

        // @TODO cas optimal ??? TODO recuperation d'un VI precalculer ??
        // @TODO je dois creer un etat intitial opt et une etat et une vitesse courante opt qui est differente de celle de MDP
        //        cout << "TODO OPTIMAL ??" << endl;
        
        // Cas MDP OPTIMAL
        ShiftAjoutMultiJob(EcheanceTailleMDPOPT,job_arrive,listeD);

        vector<int> EtatMDPOPT;
        CalculEtatMDP(EcheanceTailleMDPOPT,listeD,listeC,maxD,EtatMDPOPT);

        //        int indexOPT = 0; bool vueOPT = 0;
        //        for (vector<vector<double> >::iterator itespOPT = espaceVI.begin(); itespOPT != espaceVI.end(); itespOPT++) {
        //            if (*itespOPT == (vector<int>())EtatMDPOPT) {
        //                indexOPT = (int)distance(espaceVI.begin(), itespOPT);
        //                vueOPT = 1;
        //                break;
        //            }
        //        }
        int indexOPT = 0; bool vueOPT = 0;
        for (auto itespOPT = EspaceEtatHashOPT.begin(); itespOPT != EspaceEtatHashOPT.end(); ++itespOPT) {
            if (*itespOPT == EtatMDPOPT) {
                indexOPT = static_cast<int>(std::distance(EspaceEtatHashOPT.begin(), itespOPT));
                vueOPT = 1;
                break;
            }
        }

        if (!vue) { // cas etat non vu lors de l'apprentissage, dans ce cas par défaut on prend vOA
            vitessecouranteMDPOPT = calcul_vitesse_OA(EtatMDPOPT);
            cout << "ETAT NON VU EN APPRENTISSAGE, PAS OPT, MAIS OA" << endl;
        } else { // cas etat vu dans lapprentissage on prend la vitesse apprise.
            //            vitessecouranteMDP = choixVitesse[boost::hash_value(EtatMDP)];//boost::hash_value
            vitessecouranteMDPOPT = SpeedHashOPT[indexOPT];//sortie_VI[1][0][indexOPT];
        }
        vitesse_MDPOPT.push_back(vitessecouranteMDPOPT);
        ApplicationVitesse(trace,EcheanceTailleMDPOPT,vitessecouranteMDPOPT,listeC,listeD);
        
        //        cout << "DONE en cours OPTIMAL ??" << endl;

        // a refaire, mùettre uen vitesse min et rajouter un ajout progressif de vetxuer taille differenets, ou mettre linfini sur des cqses mqis idoiot
        //        s = max(calcul_OA_espace_gen((*it)),0)
        
//        /*** Qlearning ***/
//        // Step 0 : calcul de l'etat suivant a partir de l'action actuel
//        ShiftAjoutMultiJob(EcheanceTailleQlearning,job_arrive,listeD);
//        vector<int> EtatQlearning;
//        CalculEtatMDP(EcheanceTailleQlearning,listeD,listeC,maxD,EtatQlearning);
//        // Recherche de la position de letat en fonction du nouvel etat considéré
//        int indexQlearning = 0; bool vueQl = 0;
//        for (vector<vector<int> >::iterator itesp = espace_detat_init.begin(); itesp != espace_detat_init.end(); itesp++) {
//            if (*itesp == EtatQlearning) {
//                indexQlearning = (int)distance(espace_detat_init.begin(), itesp);
//                vueQl = 1;
//                break;
//            }
//        }
//        indexQlearningprec = indexQlearning;
//        // Choix de la vitesse precedente pour la premire iteration, sinon cest la vitesse choisie à l'itération précédente
//        if (i==0) vitessecouranteQlearning = calcul_vitesse_OAtrace(trace,EtatQlearning,listeC); // @TODO ca va pas on veut letat precedent !
//        // Q(s',a), todo recuperer la vitesse max pour letat suivant
//        // Attention le min en fonction des vitesses admissibles ou decide t on de la vitesse minimale ?
//        // Contrainte de mon probleme
//        //        double vitessechoisieQlearning = EtatQlearning[0];
//        // Contrainte vitesse superieur au min du premier pas validé
//        double maxNextQ = *std::min_element(QlearningValue[indexQlearning].begin()+(int)EtatQlearning[0],QlearningValue[indexQlearning].end());
//        int indexMin = std::distance(QlearningValue[indexQlearning].begin(), std::min_element(QlearningValue[indexQlearning].begin()+(int)EtatQlearning[0], QlearningValue[indexQlearning].end()));
//        
//        vitessecouranteQlearning = indexMin; // @TODO a verifier : on souhaite la valeur de la vitesse et non l'index !
//        ApplicationVitesse(trace,EcheanceTailleQlearning,vitessecouranteQlearning,listeC,listeD);
//        // Formule Q-Learning
//        QlearningValue[indexQlearningprec][vitessecouranteQlearning] = QlearningValue[indexQlearningprec][vitessecouranteQlearning]+ ratelearningtime * (cout_nrj(vitessecouranteQlearning,maxS) + discount_factor * maxNextQ - QlearningValue[indexQlearningprec][vitessecouranteQlearning]);
//        
//        if (std::distance(QlearningValue[75].begin(), std::min_element(QlearningValue[75].begin()+(int)espace_detat_init[75][0], QlearningValue[75].end())) != 5)
//            cout << i << " => etat 5,10,10 => " << std::distance(QlearningValue[75].begin(), std::min_element(QlearningValue[75].begin()+(int)espace_detat_init[75][0], QlearningValue[75].end())) << endl;
     
        
        //        =======

//        // ============================================================================
//        // STEP 0 : Récupération de l'état courant s et choix de l'action a
//        // ============================================================================
////        indexS = indexQlearning_courant; // L'index de l'état s courant (défini au pas précédent)
//
//        // Sélection de l'action a (vitesse) pour l'état courant s
//        // Note : Si c'est un problème de MINIMISATION du coût, on prend le min
//        auto start_it = QlearningValue[indexQlearning].begin() + (int)EtatQlearning[0];
//        auto min_it = std::min_element(start_it, QlearningValue[indexQlearning].end());
//
//        int actionA = std::distance(QlearningValue[indexQlearning].begin(), min_it); // Vitesse choisie
//        vitessecouranteQlearning = actionA;

        
        
        
//        // ============================================================================
//        // STEP 1 : Prise en compte de l'ALÉA sur l'état courant
//        // ============================================================================
//        // L'aléa arrive et modifie les files / requêtes
//        ShiftAjoutMultiJob(EcheanceTailleQlearning, job_arrive, listeD);
//
//        // On calcule l'état courant (qui intègre larrivee de laléa)
//        vector<int> EtatQlearning;
//        CalculEtatMDP(EcheanceTailleQlearning, listeD, listeC, maxD, EtatQlearning);
//
//        // Recherche de l'index de l'état courant dans lespace detat
//        int indexQlearning = 0;
//        bool vueQl = false;
//        for (auto itesp = espace_detat_init.begin(); itesp != espace_detat_init.end(); ++itesp) {
//            if (*itesp == EtatQlearning) {
//                indexQlearning = (int)std::distance(espace_detat_init.begin(), itesp);
//                vueQl = true;
//                break;
//            }
//        }
//
//        //        // ============================================================================
//        //        // STEP 2 : Choix de l'ACTION a (Vitesse) basé sur l'état s courant
//        //        // ============================================================================
//        //        int offset_vitesse = (int)EtatQlearning[0]; // Vitesse minimale admissible
//        //
//        //        // Sélection de la vitesse optimale pour l'état courant indexS
//        //        auto start_it = QlearningValue[indexQlearning].begin() + offset_vitesse;
//        //        auto min_it = std::min_element(start_it, QlearningValue[indexQlearning].end());
//        //
//        //        int actionA = (int)std::distance(QlearningValue[indexQlearning].begin(), min_it);
//        //        vitessecouranteQlearning = actionA;
//        
//        // ============================================================================
//        // STEP 2 : Choix de l'ACTION a (Vitesse) via EPSILON-GREEDY
//        // ============================================================================
//        int offset_vitesse = (int)EtatQlearning[0]; // Vitesse minimale admissible
//        int bound_vitesse = *std::max_element(EtatQlearning.begin(), EtatQlearning.end());
//        // Vitesse minimale admissible
//        int nombre_actions_possibles = bound_vitesse - offset_vitesse + 1;
//
//        int actionA;
//        double epsilon = 0.1; // 10% d'exploration (à ajuster)
//
//        // Tirage aléatoire entre 0.0 et 1.0
//        double random_val = (double)rand() / RAND_MAX;
//
//        if (random_val < epsilon) {
//            // --- EXPLORATION : Choix d'une vitesse aléatoire parmi les valides ---
//            int random_offset = rand() % nombre_actions_possibles;
//            actionA = offset_vitesse + random_offset;
//        } else {
//            // --- EXPLOITATION : Choix de la vitesse qui minimise le coût Q(s, a) ---
//            auto start_it = QlearningValue[indexQlearning].begin() + offset_vitesse;
//            auto min_it = std::min_element(start_it, QlearningValue[indexQlearning].end());
//            actionA = (int)std::distance(QlearningValue[indexQlearning].begin(), min_it);
//        }
//
//        vitessecouranteQlearning = actionA;
//
//        // ============================================================================
//        // STEP 3 : Application de l'action a et calcul du COÛT (Récompense)
//        // ============================================================================
//        ApplicationVitesse(trace, EcheanceTailleQlearning, vitessecouranteQlearning, listeC, listeD);
//        double cout = cout_nrj(vitessecouranteQlearning, maxS);
//
//        // ============================================================================
//        // STEP 4 : Calcul de l'état SUIVANT s' (après application de la vitesse)
//        // ============================================================================
//        vector<int> EtatQlearningSuivant;
//        ShiftAjoutMultiJob(EcheanceTailleQlearning,job_arrive,listeD); // deadlien - 1, non ca ne va pas car je prends pas en compte les arrive
//        CalculEtatMDP(EcheanceTailleQlearning, listeD, listeC, maxD, EtatQlearningSuivant);
//
//        int indexSuivant = 0;
//        for (auto itesp = espace_detat_init.begin(); itesp != espace_detat_init.end(); ++itesp) {
//            if (*itesp == EtatQlearningSuivant) {
//                indexSuivant = (int)std::distance(espace_detat_init.begin(), itesp);
//                break;
//            }
//        }
//
//        // ============================================================================
//        // STEP 5 : Évaluation du meilleur coût futur et MISE À JOUR de Q(s, a)
//        // ============================================================================
//        // min Q(s', a') pour l'état suivant
//        auto start_next_it = QlearningValue[indexSuivant].begin() + (int)EtatQlearningSuivant[0];
//        double minNextQ = *std::min_element(start_next_it, QlearningValue[indexSuivant].end());
//
//        // Équation de Bellman (Minimisation du coût)
//        double currentQ = QlearningValue[indexQlearning][actionA];
//        QlearningValue[indexQlearning][actionA] = currentQ + ratelearningtime * (cout + discount_factor * minNextQ - currentQ);
//                
                
        // ============================================================================
        // ÉTAPE 1 : État courant Wn
        // ============================================================================
        // EtatQlearning correspond à l'état du système au début de l'étape n (avant choix de la vitesse)
        vector<int> EtatQlearning;
        CalculEtatMDP(EcheanceTailleQlearning, listeD, listeC, maxD, EtatQlearning);

        // Recherche de l'index de W_n dans l'espace d'état
        int indexQlearning = 0;
        for (auto itesp = espace_detat_init.begin(); itesp != espace_detat_init.end(); ++itesp) {
            if (*itesp == EtatQlearning) {
                indexQlearning = (int)std::distance(espace_detat_init.begin(), itesp);
                break;
            }
        }

        // ============================================================================
        // ÉTAPE 2 : Choix de la vitesse S_n via hn(W_n) [Epsilon-Greedy]
        // ============================================================================
        int offset_vitesse = (int)EtatQlearning[0]; // Vitesse minimale admissible dans l'état W_n
        int bound_vitesse = *std::max_element(EtatQlearning.begin(), EtatQlearning.end());
        int nombre_actions_possibles = bound_vitesse - offset_vitesse + 1;

        double epsilon = 0.1; // Seuil d'exploration

        double random_val = (double)rand() / RAND_MAX;

        if (random_val < epsilon) {
            // --- EXPLORATION ---
            int random_offset = rand() % nombre_actions_possibles;
            vitessecouranteQlearning = offset_vitesse + random_offset;
        } else {
            // --- EXPLOITATION : min Q(W_n, s) ---
            auto start_it = QlearningValue[indexQlearning].begin() + offset_vitesse;
            auto min_it = std::min_element(start_it, QlearningValue[indexQlearning].end());
            vitessecouranteQlearning = (int)std::distance(QlearningValue[indexQlearning].begin(), min_it);
        }

        // ============================================================================
        // ÉTAPE 3 : Arrivée des nouveaux travaux (A_{n+1}) & Transition d'état
        // W_{n+1} <- Succ(W_n, S_n, A_{n+1})
        // ============================================================================
        // 1. On applique d'abord la vitesse choisie S_n sur les tâches actuelles
        ApplicationVitesse(trace, EcheanceTailleQlearning, vitessecouranteQlearning, listeC, listeD);
        // 2. On intègre les nouveaux travaux arrivants A_{n+1} (job_arrive)
        ShiftAjoutMultiJob(EcheanceTailleQlearning, job_arrive, listeD);
        // 3. Calcul du nouvel état W_{n+1} résultant
        vector<int> EtatSuivant;
        CalculEtatMDP(EcheanceTailleQlearning, listeD, listeC, maxD, EtatSuivant);

        int indexEtatSuivant = 0;
        for (auto itesp = espace_detat_init.begin(); itesp != espace_detat_init.end(); ++itesp) {
            if (*itesp == EtatSuivant) {
                indexEtatSuivant = (int)std::distance(espace_detat_init.begin(), itesp);
                break;
            }
        }

        // ============================================================================
        // ÉTAPE 4 : Calcul du coût immédiat Power(S_n)
        // ============================================================================
        double cout = cout_nrj(vitessecouranteQlearning, maxS);

        // ============================================================================
        // ÉTAPE 5 : Évaluation du meilleur coût futur min_{s'} Q(W_{n+1}, s')
        //           et Mise à jour de Q(W_n, S_n)
        // ============================================================================
        // Recherche du coût minimal accessible depuis l'état W_{n+1}
        auto start_next_it = QlearningValue[indexEtatSuivant].begin() + (int)EtatSuivant[0];
        double min_next_Q = *std::min_element(start_next_it, QlearningValue[indexEtatSuivant].end());

        // Équation : Q(W_n, S_n) <- (1 - lambda) * Q(W_n, S_n) + lambda * (Power(S_n) + gamma * min_{s'} Q(W_{n+1}, s'))
        double current_Q = QlearningValue[indexQlearning][vitessecouranteQlearning];

        QlearningValue[indexQlearning][vitessecouranteQlearning] = current_Q + ratelearningtime * (cout + discount_factor * min_next_Q - current_Q);
        
        /// ==============================================================================
        
        cout_OA_Online += cout_nrj(vitessecouranteOA,INFINITY);
        totvitesseOA += vitessecouranteOA;
        totvitesseMDP += vitessecouranteMDP;
        cout_MDP_Online += cout_nrj(vitessecouranteMDP,INFINITY);
        totvitesseMDPOPT += vitessecouranteMDPOPT;
        cout_MDPOPT_Online += cout_nrj(vitessecouranteMDPOPT,INFINITY);
        // cout total du Qlearning
        totvitesseQlearning += vitessecouranteQlearning;
        cout_Qlearning_Online += cout_nrj(vitessecouranteQlearning,INFINITY);

        if (vitessecouranteMDP != vitessecouranteMDPOPT)
            LOG("Vitesses: OA " << vitessecouranteOA << " Online " << vitessecouranteMDP << " OPTIMAL " << vitessecouranteMDPOPT);
        if (trace) {
            i += TimeStepArrivalDate;
        } else {
            i++;
        }
    }

    
    cout << "cout_OA " << cout_OA_Online/(double)simu << "  et online " << cout_MDP_Online/(double)simu << " et OPTIMAL " <<  cout_MDPOPT_Online/(double)simu << " Qlearning " << cout_Qlearning_Online/(double)simu << endl;
    
    LOG("cout_OA " << cout_OA_Online/(double)simu << "  et online " << cout_MDP_Online/(double)simu << " et OPTIMAL " <<  cout_MDPOPT_Online/(double)simu);
    LOG("% de différence, overcost de OA vs online, (Cout_OA - cout_online)/cout_online: " << (double)(cout_OA_Online - cout_MDP_Online)*100/(double)cout_MDP_Online);
    LOG("% de différence, overcost de online vs OPTIMAL, (Cout_online - cout_optimal)/cout_optimal: " << (double)(cout_MDP_Online - cout_MDPOPT_Online)*100/(double)cout_MDPOPT_Online);
    if ((double)(cout_MDP_Online - cout_MDPOPT_Online)*100/(double)cout_MDPOPT_Online < 0) {
        cout << "=====> STOP : " <<  (double)(cout_MDP_Online - cout_MDPOPT_Online)*100/(double)cout_MDPOPT_Online << endl;
    } else {
        cout << "OK : " << (double)(cout_MDP_Online - cout_MDPOPT_Online)*100/(double)cout_MDPOPT_Online << endl;
        LOG("OK");
    }
    // @TODO ajouter les sortie MDPOPT pour reutiliser l'optimql ensuite
    // ATTENTION LE CAS jobs differents nest pas pris en compte, a gerer !!!!
    
    vector<vector<double> > sortie;
    sortie.push_back(vitesse); sortie.push_back(vitesse_OA);
    double OAvsOnline = (double)(cout_OA_Online - cout_MDP_Online)*100/(double)cout_MDP_Online;
    vector<double> cout_politiquesOAEtOnline;
    cout_politiquesOAEtOnline.push_back(cout_MDP_Online);
    cout_politiquesOAEtOnline.push_back(cout_OA_Online);
    cout_politiquesOAEtOnline.push_back(OAvsOnline);
    sortie.push_back(cout_politiquesOAEtOnline);
    // Rajout du cas MDP optimal comparer a MDP sur Plearned
    sortie.push_back(vitesse_MDPOPT);
    vector<double> cout_politiquesOPTEtOnline;
    double onlinevsOPT = (double)(cout_MDP_Online - cout_MDPOPT_Online)*100/(double)cout_MDPOPT_Online;
    cout_politiquesOPTEtOnline.push_back(cout_MDPOPT_Online);
    cout_politiquesOPTEtOnline.push_back(onlinevsOPT);
    sortie.push_back(cout_politiquesOPTEtOnline);

    // @DONE recuperation de sortie = [vitesse, vitesse_OA] et rajout au resultat des iterations precedentes
    // @DONE recuperer cout_OA_Online ET cout_MDP_Online.
    // vecteur de sortie = (vitesse, vitesseOA,cout_politiquesOAEtOnline [cout_MDP_Online,cout_OA_Online,OAvsOnline])
    return sortie;
}

/********************************************************************************/
/**** Changment detat pour espace detat compact (saut_i,d_i)    ******************/
/*** Entrée: Etat vector<int>, job arrivee et vitesse                         ***/
/*** Sortie: Etat suivant vector<int>                                         ***/
/********************************************************************************/
int ChangementEtatTravailRestant(vector<int> etat_prec, vector<int> & etat_suiv, int vitesse_courante, int ct, int dt) {
    // Speed Shift -vitesse_courante
    for (int i=0; i<etat_prec.size(); i++)
    etat_prec[i]=max(etat_prec[i]-vitesse_courante,0);
    
    // Time Shift, -1 deadline
    etat_prec.erase(etat_prec.begin());
    etat_prec.push_back(etat_prec[(int)(etat_prec.size())-1]);
    
    // Parcours le vecteur et rajoute ct, dt au bon endroit
    if (ct!=0) {
        for (int i=dt-1; i<etat_prec.size(); i++)
        etat_prec[i]+=ct;
    }
    etat_suiv = etat_prec;
    return 0;
}
// Cas plusieurs jobs en arrivées
int ChangementEtatTravailRestantPlusieursJobs(vector<int> etat_prec, vector<int> & etat_suiv, int vitesse_courante, vector<vector<int> > & JobsArrives) {
    // Speed Shift - vitesse_courante
    for (int i=0; i<etat_prec.size(); i++)
    etat_prec[i]=max(etat_prec[i]-vitesse_courante,0);
    
    // Time Shift, -1 deadline
    etat_prec.erase(etat_prec.begin());
    etat_prec.push_back(etat_prec[(int)(etat_prec.size())-1]);
    
    // Parcours le vecteur et rajoute ct, dt au bon endroit
    for (int i=0;i<JobsArrives.size(); i++) {
        int ct = JobsArrives[i][0]; int dt = JobsArrives[i][1];
        if (ct!=0) {
            for (int i=dt-1; i<etat_prec.size(); i++)
            etat_prec[i]+=ct;
        }
    }
    
    etat_suiv = etat_prec;
    return 0;
}

/** Apprentissage_Matrice_proba_Justearrive: Apprentissage de la matrice de proba à partir des traces et donc des jobs arrivés
 ** Input  :
 ** 
 ** Output :
 ** 
 **/
//int Apprentissage_Matrice_proba_Justearrive(mt19937 generator,uniform_real_distribution<double> dis,int nbSimu,vector<vector<double> > & espaceEtat,double discfact, int maxP, int maxC, int maxD, int maxS, map<int,vector<Job> > & matrix_job, unordered_map<size_t,vector<int> > & EspaceEtatHash,  unordered_map<size_t,double> & ValueHash,unordered_map<size_t,double> & SpeedHash,unordered_map<size_t,double> & VitesseGen_MatrixProb, double epsProba, double epsVI, bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger,int TimeStepArrivalDate) {
int Apprentissage_Matrice_proba_Justearrive(mt19937 generator,uniform_real_distribution<double> dis,int nbSimu,vector<vector<double> > & espaceEtat,double discfact, int maxP, int maxC, int maxD, int maxS, map<int,vector<Job> > & matrix_job, vector<vector<int> > & EspaceEtatHash, vector<double> & ValueHash, vector<double> & SpeedHash, vector<vector<int> > & EspaceEtatHashOPT, vector<double> & ValueHashOPT, vector<double> & SpeedHashOPT, vector<double> & VitesseGen_MatrixProb, double epsProba, double epsVI, bool trace, map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger,int TimeStepArrivalDate,vector<map<int, vector<Job> > > ResJob, vector<double> & probadiffApp) {
    
    // P(a) avec a \in \MA, où \MA est la liste (ct,dt) par ordre croissant en ct puis en dt
    unordered_map<size_t,vector<vector<int> > > JobArrivalHachProba;
    unordered_map<size_t,double> ProbaJobArrival,Nvisit; // @TODO question t ou nbre de visit ????? A verifier, dans le nouvel algo
    unordered_map<size_t,vector<vector<int> > >::iterator itK;
    vector<vector<int> > job_arrive,output;
    vector<int> JobArrive;
    size_t Cle;
    int i=0,ct,dt,deb;
    
    
    // Version Optimale
    unordered_map<size_t,vector<vector<int> > > JobArrivalHachProbaOPT;
    unordered_map<size_t,double> ProbaJobArrivalOPT;
    unordered_map<size_t,vector<vector<int> > >::iterator itKOPT;
    int maxSize=0, maxDeadline=0;
    size_t jobIndex = 0;   // clé qui s'incrémente pour chaque job
    double sommeArrivals = 0.0;  // <- pour accumuler toutes les arrival_rate
//    for (auto &pair : matrix_job) {
//        int cleMatrix = pair.first;              // clé du map<int, vector<Job>>
//        vector<Job> & jobs = pair.second;        // liste des jobs pour cette clé
//        for (const Job &j : jobs) {
//            // ---- 1) Ajouter la probabilité d’arrivée ----
//            ProbaJobArrivalOPT[jobIndex] = j.arrival_rate;
//            // Ajout dans la somme
//            sommeArrivals += j.arrival_rate;
//            // ---- 2) Ajouter les caractéristiques du job ----
//            JobArrivalHachProbaOPT[jobIndex] = {
//                { j.taille, j.deadline }
//            };
//            LOG("probaOPT: " << ProbaJobArrivalOPT[jobIndex]);
//            LOG("JobOPT  : " << JobArrivalHachProbaOPT[jobIndex]);
//            maxSize = max(maxSize, j.taille);
//            maxDeadline = max(maxDeadline, j.deadline);
//            jobIndex++;
//        }
//    }
    
    // Pour faciliter la recherche de job existant, on peut créer un map temporaire
    // qui mappe les caractéristiques d'un job vers son index dans JobArrivalHachProbaOPT
    unordered_map<string, size_t> jobKeyToIndex;
    for (auto &pair : matrix_job) {
        vector<Job> & jobs = pair.second;
        for (const Job &j : jobs) {
            // Créer une "clé" unique basée sur les caractéristiques
            string key = to_string(j.taille) + "_" + to_string(j.deadline);
            if (jobKeyToIndex.find(key) != jobKeyToIndex.end()) {
                // Job déjà présent → ajouter la probabilité
                size_t existingIndex = jobKeyToIndex[key];
                ProbaJobArrivalOPT[existingIndex] += j.arrival_rate;
            } else {
                // Nouveau job → ajouter normalement
                ProbaJobArrivalOPT[jobIndex] = j.arrival_rate;
                JobArrivalHachProbaOPT[jobIndex] = {
                    { j.taille, j.deadline }
                };
                jobKeyToIndex[key] = jobIndex;
                // Mettre à jour maxSize et maxDeadline si besoin
                maxSize = max(maxSize, j.taille);
                maxDeadline = max(maxDeadline, j.deadline);
                LOG("probaOPT: " << ProbaJobArrivalOPT[jobIndex]);
                LOG("JobOPT  : " << JobArrivalHachProbaOPT[jobIndex]);
                jobIndex++;
            }
            // Toujours ajouter à la somme totale
            sommeArrivals += j.arrival_rate;
        }
    }

    
    
    // 3) Placer la somme dans ProbaJobArrivalOPT[0]
    jobIndex++;
    ProbaJobArrivalOPT[jobIndex] = 1-sommeArrivals;
    JobArrivalHachProbaOPT[jobIndex] = {{0,0}};
    
    // <=========== Création de l'espace detat OPTIMAL ===========>
    vector<vector<double> > espace_detat_OPT,espaceEtatOPT;

    // maxSize
    espaceEtatOPT = creation_espace_detat(maxC*(maxD-1),maxD,espace_detat_OPT);
    maxS = 15; // maxS = maxtaille*maxD;
    vector<int> etatSuivantOPT;
    vector<double> ValeurPossOPT;
    vector<double>::iterator itMaxOPT;
    vector<double> ValueHashPrecOPT;
    int iterOPT=0;
    //    vector<vector<int> > EspaceEtatHashOPT; vector<double> ValueHashOPT; vector<double> SpeedHashOPT;
    // Init
    for (vector<vector<double> >::iterator it = espaceEtatOPT.begin(); it != espaceEtatOPT.end(); it++) {
        vector<int> etatOPT((*it).begin(), (*it).end());
        EspaceEtatHashOPT.push_back(etatOPT);
        ValueHashOPT.push_back(0);
        ValueHashPrecOPT.push_back(0);
        SpeedHashOPT.push_back(0);
    }
    // <=========== 2) Value Iteration OPTIMAL ===========>
    // On peut etre intelligent pour l'OPTIMAL, on connait notre deadline maximale et notre taille maximale; lespace detat peut donc etre naturellement reduit.
    LOG("==> DEBUT Value iteration OPTIMAL sur les jobs");
    //    auto it = ProbaJobArrival.begin();   // test
    //    it->second = 0.20;
    //    it++;
    //    it->second = 0.80;
    while (true) {
        iterOPT++;
        if(!(spanProbaMatrix(ValueHashOPT,ValueHashPrecOPT,epsVI) > epsVI) && iterOPT>1) {
            LOG("value: " << epsVI << " au bout de " << iterOPT << " itérations");
            break;
        }
        ValueHashPrecOPT=ValueHashOPT;
        for (vector<vector<int> >::iterator it = EspaceEtatHashOPT.begin(); it != EspaceEtatHashOPT.end(); it++) {
            double valueOPT=0;
            for (int s = max(calcul_OA_espace_gen((*it)),0); s<=(*it)[(*it).size()-1];s++) {
                valueOPT = cout_nrj((double)s,(double)maxS);
                // Parcours des jobs possibles
                for (unordered_map<size_t,vector<vector<int> > >::iterator itJob = JobArrivalHachProbaOPT.begin(); itJob!=JobArrivalHachProbaOPT.end(); itJob++) {
                    ChangementEtatTravailRestantPlusieursJobs((*it),etatSuivantOPT,s,itJob->second);
                    // Trouver la position de letat suivant
                    vector<vector<int> >::iterator itp = std::find (EspaceEtatHashOPT.begin(), EspaceEtatHashOPT.end(), etatSuivantOPT);
                    valueOPT += discfact * round(10.*ProbaJobArrivalOPT[itJob->first])/10. * ValueHashPrecOPT[(int)distance(EspaceEtatHashOPT.begin(), itp)];
                }
                ValeurPossOPT.push_back(valueOPT);
            }
            itMaxOPT = min_element(ValeurPossOPT.begin(), ValeurPossOPT.end());
            ValueHashOPT[(int)distance(EspaceEtatHashOPT.begin(), it)] = *itMaxOPT;
            SpeedHashOPT[(int)distance(EspaceEtatHashOPT.begin(), it)] = (double)distance(ValeurPossOPT.begin(),itMaxOPT) + (double)calcul_OA_espace_gen((*it));
            ValeurPossOPT.clear();
        }
    }
    LOG(EspaceEtatHashOPT.size() << " et Hash table: " << espaceEtatOPT.size());
    LOG("State where the speed is different from OA policy speed");

    
    // <=========== 1) Apprentissage de P(a), la proba des arrivées sur nbSimu / Learning algo ===========>
    // @TODO creer en parallele lespace detat, ajout des espaces detats a chaque nouvelle arrivee
    // Pour chaque a => P(a), qui est amélioré à chaque pas d'iteration
    // P(a) = [JobArrivalHachProba, ProbaJobArrival] // Table de hachage avec la même clef boost::hash_value
    LOG("==> DEBUT CREATION FUNCTION ARRIVAL PROBA");
    while (i < nbSimu) {
        deb = JobsList.begin()->first; // creation du job arrivee
        if (!trace) {
            job_arrive.clear();
            output = simulation_job_generale_mersennetwister(generator,dis, matrix_job, maxS, maxD,maxP,1);
            ct=output[0][0]; dt=output[1][0];
            JobArrive = {ct,dt};
            job_arrive.push_back(JobArrive);
        } else {
            // <====== Cas multijob avec traces ======>
            //            job_arrive.clear();
            //            // Parcours la liste de jobs pour entre deux pas de temps entier
            //            for (int j=i; j<i+(double)TimeStepArrivalDate; j++) {
            //                if (JobsList.find(j+deb) != JobsList.end()) {
            //                    // Cas arrivée on récupére son c et d
            //                    ct = ReduceSizeInteger[JobsList[j+deb][1]];
            //                    dt = ReduceDeadlineInteger[JobsList[j+deb][2]];
            //                    JobArrive = {ct,dt};
            //                    job_arrive.push_back(JobArrive);
            //                }
            //            }
            //            if (job_arrive.empty()) {
            //                JobArrive = {0,0};
            //                job_arrive.push_back(JobArrive);
            //            }
        }
        // Several Jobs
        Cle = boost::hash_value(job_arrive);
        
        // Parcours de l'esemble \MA pour retrouver le job arrivée.
        itK = JobArrivalHachProba.find(Cle);
        if (itK != JobArrivalHachProba.end()) {
            // @DONE Mise à jour de P(a)
            ProbaJobArrival[Cle] = Nvisit[Cle]/(Nvisit[Cle]+1)*ProbaJobArrival[Cle] + 1/(Nvisit[Cle]+1); // Equation 8
            Nvisit[Cle]+=1;
        } else {
            // Rajout dans la liste
            JobArrivalHachProba[Cle] = job_arrive;
            Nvisit[Cle] = 0;
            ProbaJobArrival[Cle] = 0; // Initialisation de P
        }
        // Pour tous les autres différents de it, mise à jour de P(a)
        for (unordered_map<size_t,double>::iterator it=ProbaJobArrival.begin();it!=ProbaJobArrival.end(); it++) {
            if (it->first != Cle)
                it->second = Nvisit[it->first]/(Nvisit[it->first]+1)*it->second;
        }
        // cas traces
        if (trace) {
            i+=TimeStepArrivalDate;
        } else {
            i+=1;
        }
    }
    LOG("==> END CREATION FUNCTION ARRIVAL PROBA");
        
    // <=========== Création de l'espace detat en fonction des arrivée / nettoyage des matrices/vecteurs ===========>
    vector<vector<double> > espace_detat_bis,espaceEtat2;
    int maxtaille = 0;
    // Iterate over the first map and remove elements with value < 0,10
    for (auto it = ProbaJobArrival.begin(); it != ProbaJobArrival.end(); ) {
        if (it->second < 0.10) {
            auto key = it->first;      // Store the key
            it = ProbaJobArrival.erase(it);      // Remove the element from map1
            JobArrivalHachProba.erase(key);          // Remove the corresponding element from map2
        } else {
            ++it; // Advance the iterator if not erased
        }
    }
    LOG("Simplified state of arrival");
    // Parcours l'ensemble des arrivées, regarde le max des sommes des c_i
    for (auto it = JobArrivalHachProba.begin(); it != JobArrivalHachProba.end(); it++) {
        int val = 0;
        for (int iti = 0; iti < it->second.size(); iti++) {
            val += it->second[iti][0];
        }
        if (val>maxtaille)
            maxtaille = val;
        //        Affiche(it->second);
        LOG("proba: " << ProbaJobArrival[it->first] << "\n"); // Si proba faible on la supprime
        LOG("proba: " << JobArrivalHachProba[it->first] << "\n"); // Si proba faible on la supprime
    }
    
    espaceEtat2 = creation_espace_detat(maxtaille,maxD,espace_detat_bis);
    maxS = 15; // maxS = maxtaille*maxD;
    vector<int> etatSuivant;
    vector<double> ValeurPoss;
    vector<double>::iterator itMax;
    vector<double> ValueHashPrec;
    int iter=0;
    size_t CleVI;
    // Init
    for (vector<vector<double> >::iterator it = espaceEtat2.begin(); it != espaceEtat2.end(); it++) {
        vector<int> etat((*it).begin(), (*it).end());
        EspaceEtatHash.push_back(etat);
        ValueHash.push_back(0);
        ValueHashPrec.push_back(0);
        SpeedHash.push_back(0);
    }
    // <=========== 2) Value Iteration sur la matrice/vecteur de proba des actions q(a) ===========>
    LOG("==> DEBUT Value iteration sur les jobs");
    //    auto it = ProbaJobArrival.begin();   // test
    //    it->second = 0.20;
    //    it++;
    //    it->second = 0.80;
    while (true) {
        iter++;
        if(!(spanProbaMatrix(ValueHash,ValueHashPrec,epsVI) > epsVI) && iter>1) {
            LOG("value: " << epsVI << " au bout de " << iter << " itérations");
            break;
        }
        ValueHashPrec=ValueHash;
        for (vector<vector<int> >::iterator it = EspaceEtatHash.begin(); it != EspaceEtatHash.end(); it++) {
            double value=0;
            for (int s = max(calcul_OA_espace_gen((*it)),0); s<=(*it)[(*it).size()-1];s++) {
                value = cout_nrj((double)s,(double)maxS);
                // Parcours des jobs possibles
                for (unordered_map<size_t,vector<vector<int> > >::iterator itJob = JobArrivalHachProba.begin(); itJob!=JobArrivalHachProba.end(); itJob++) {
                    ChangementEtatTravailRestantPlusieursJobs((*it),etatSuivant,s,itJob->second);
                    // Trouver la position de letat suivant
                    vector<vector<int> >::iterator itp = std::find (EspaceEtatHash.begin(), EspaceEtatHash.end(), etatSuivant);
                    value += discfact * round(10.*ProbaJobArrival[itJob->first])/10. * ValueHashPrec[(int)distance(EspaceEtatHash.begin(), itp)];
                }
                ValeurPoss.push_back(value);
            }
            itMax = min_element(ValeurPoss.begin(), ValeurPoss.end());
            ValueHash[(int)distance(EspaceEtatHash.begin(), it)] = *itMax;
            SpeedHash[(int)distance(EspaceEtatHash.begin(), it)] = (double)distance(ValeurPoss.begin(),itMax) + (double)calcul_OA_espace_gen((*it));
            ValeurPoss.clear();
        }
    }
    LOG(EspaceEtatHash.size() << " et Hash table: " << espaceEtat2.size());
    LOG("State where the speed is different from OA policy speed");
    
    
    // @TODO recuperer les valeur interessante : JobArrivalHachProba, ProbaJobArrival pour chaque simulation. Avec matrix_job, on peut tracer qt-q
    // @TODO comparer la valeur de Resjob vrai valeur AVEC la valeur apprise probaJob Arrival
    ResJob;
    
    // @TODO test a nettoyer
    
    // Fusion des jobs identiques
    vector<map<int, vector<Job> > >  FusionResJob = ResJob;
    // Pour utiliser pair<int, int> comme clé de unordered_map
    struct pair_hash {
        std::size_t operator() (const std::pair<int, int>& p) const {
            return std::hash<int>()(p.first) ^ std::hash<int>()(p.second << 1);
        }
    };
    
    for (auto& mapElem : FusionResJob) {
            for (auto& [key, jobList] : mapElem) {
                std::unordered_map<std::pair<int, int>, Job, pair_hash> fusionMap;

                for (const auto& job : jobList) {
                    std::pair<int, int> fusionKey = {job.taille, job.deadline};

                    if (fusionMap.find(fusionKey) == fusionMap.end()) {
                        fusionMap[fusionKey] = job;
                    } else {
                        fusionMap[fusionKey].arrival_rate += job.arrival_rate;
                    }
                }

                // Remplacer l'ancienne liste par la nouvelle fusionnée
                jobList.clear();
                for (const auto& [key, mergedJob] : fusionMap) {
                    jobList.push_back(mergedJob);
                }
            }
        }
    
    
//    unordered_map<size_t,vector<vector<int> > > JobArrivalHachProba;
//    unordered_map<size_t,double> ProbaJobArrival,Nvisit; // @TODO question t ou nbre de visit ????? A verifier, dans le nouvel algo
    //@TODO sur matrixJob map<int,vector<Job> > & matrix_job
    vector<Job> test = matrix_job[0];
    
    vector<vector<double>> resultatApprentisssage;

    for (const auto& [key, matrices] : JobArrivalHachProba) {
        // Vérifier que la clé existe dans ProbaJobArrival
        if (ProbaJobArrival.find(key) == ProbaJobArrival.end())
            continue;

        double proba = ProbaJobArrival.at(key);

        for (const auto& vecInt : matrices) {
            vector<double> ligne;
            // Copier les int en double
            for (int val : vecInt) {
                ligne.push_back(static_cast<double>(val));
            }
            // Ajouter la probabilité à la fin
            ligne.push_back(proba);

            resultatApprentisssage.push_back(std::move(ligne));
        }
    }

    vector<vector<double>> test_app = resultatApprentisssage;
    
    for (auto& res : test_app) {
        if (res.size() < 3) continue;

        int taille = static_cast<int>(res[0]);
        int deadline = static_cast<int>(res[1]);

        // Cherche tous les jobs avec cette taille et deadline
        for (const auto& [key, jobs] : matrix_job) {
            for (const auto& job : jobs) {
                if (job.taille == taille && job.deadline == deadline) {
                    res[2] -= job.arrival_rate;  // Soustraction cumulée
                }
            }
        }
    }
    
    std::vector<double> probaArrive;

    for (const auto& ligne : test_app) {
        if (ligne.size() >= 3) {
            if (!(ligne[0] == 0 && ligne[1] == 0)) {
                probaArrive.push_back(ligne[2]);
            }
        }
    }

    LOG("test " <<  probaArrive);
    // la norme 1, soit la norme des ecarts
    double somme = 0;
    for (double val : probaArrive) {
        somme += std::fabs(val); // ou std::abs(val)
    }
    if (somme<0) {
        cout << "ERROR" << endl;
    }
    double NormeUneIteration = somme; //*max_element(probaArrive.begin(), probaArrive.end());
    LOG("span norme pour ecart entre vrai et appris : " << NormeUneIteration);
    probadiffApp.push_back(NormeUneIteration);
    return 0;
}
