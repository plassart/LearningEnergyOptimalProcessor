//
//  parserTraces.cpp
//  finite_case
//
//  Created by Stéphan on 27/03/2020.
//  Copyright © 2020 Stéphan. All rights reserved.
//

#include "parserTraces.hpp"
#include "backward_resolution.hpp"

#include <numeric>      // std::accumulate
#include <algorithm>
#include  <random>
#include  <iterator>

template<typename Iter, typename RandomGenerator>
Iter select_randomly(Iter start, Iter end, RandomGenerator& g) {
    std::uniform_int_distribution<> dis(0, std::distance(start, end) - 1);
    std::advance(start, dis(g));
    return start;
}

template<typename Iter>
Iter select_randomly(Iter start, Iter end) {
    static random_device rd;
    static mt19937 gen(rd());
    return select_randomly(start, end, gen);
}

//        // Case, we search in all the folder with filesystem librairy
//        map<string,vector<vector<int> > > taskAct;
//        boost::filesystem::recursive_directory_iterator end;
//        string tasknumber;
//        for (boost::filesystem::recursive_directory_iterator it("/Users/stephan/WORKSPACE/these/TRACES/20120502_Trace-Packet/pycpa-trace/trace_extraction/results/93_02_1-truncated/intermediateFiles/act"); it != end; ++it) {
//                std::cout << *it << std::endl;
//                char * pch = strtok((char *)(*it),"/");
//                vector<string> Vectlien;
//                while (pch != NULL) {
//                        Vectlien.push_back((string)(pch));
//                        pch = strtok (NULL,";");
//                }
//                taskAct[Vectlien[(int)(Vectlien.size())-1]] = ActivationTimeList((it.path()).c_str(),1);
//        }
int pgcd(int a, int b) {
    if (b == 0)
        return a;
    return pgcd(b, a % b);
}

/**
 Function: Recover the activation time of job in Folder \act
 Input: pointer on file,
 Output: vector numTask
 **/
vector<vector<int> > ActivationTimeList (const char *s, int numTask){
    vector<int> ActTimeEarliest,ActTimeLatest;
    
    // @TODO Scan the file to retireve the activation time
    if (s == NULL) {
        std::cout<<"Erreur : il n'y a pas de nom de fichier passé en paramètre"<<std::endl;
    } else {
        ifstream fichier(s);
        if (fichier){
            string line;
            char * pch;
            getline(fichier,line); // Suppress the first line
            while (getline(fichier,line)) {
                pch = strtok(&line[0],";");
                while (pch != NULL) {
                    ActTimeEarliest.push_back((int)atoi(pch));
                    pch = strtok (NULL,";");
                    ActTimeLatest.push_back((int)atoi(pch));
                    pch = strtok (NULL,";");
                }
            }
        } else {
            std::cerr<<"Erreur : le fichier "<< s <<" n'existe pas."<<std::endl;
        }
        fichier.close();
        
    }
    vector<vector<int> > sortie; sortie.push_back(ActTimeEarliest); sortie.push_back(ActTimeLatest);
    return sortie;
}

// @TODO Hash_table ou map pour recuperer pour chaque job wcet
map<string,vector<int> > TaskET_RT (const char *s, int numTask){
    map<string,vector<int> > TaskET_RT;
    if (s == NULL) {
        std::cout<<"Erreur : il n'y a pas de nom de fichier passé en paramètre"<<std::endl;
    } else {
        ifstream fichier(s);
        if (fichier){
            string line;
            char * pch;
            for (int i=0; i<5; i++)
                getline(fichier,line);
            while (getline(fichier,line)) {
                pch = strtok(&line[0],";");
                vector<int> value;
                string index = (string)(pch);
                pch = strtok (NULL,";");
                while (pch != NULL) {
                    value.push_back((int)atoi(pch));
                    pch = strtok (NULL,";");
                }
                TaskET_RT[index] = value;
            }
            
        } else {
            std::cerr<<"Erreur : le fichier "<< s <<" n'existe pas."<<std::endl;
        }
        fichier.close();
    }
    return TaskET_RT;
}

map<string, string> Task_type (const char *s, int numTask){
    map<string, string> Task_type;
    if (s == NULL) {
        std::cout<<"Erreur : il n'y a pas de nom de fichier passé en paramètre"<<std::endl;
    } else {
        ifstream fichier(s);
        if (fichier){
            string line;
            char * pch;
            getline(fichier,line);
            while (getline(fichier,line)) {
                pch = strtok(&line[0],";");
                vector<int> value;
                pch = strtok (NULL,";");
                string index = (string)(pch); // recover task number in hexa
                index.erase(0,2); // suppress the two first tokens
                transform(index.begin(), index.end(), index.begin(), ::tolower); // switch from uppercase to lowercase letter
                pch = strtok (NULL,";");
                pch = strtok (NULL,";");
                pch = strtok (NULL,";");
                string type = (string)(pch);
                while (pch != NULL)
                    pch = strtok (NULL,";");
                Task_type[index] = type;
            }
            
        } else {
            std::cerr<<"Erreur : le fichier "<< s <<" n'existe pas."<<std::endl;
        }
        fichier.close();
    }
    return Task_type;
}

int Output_values (map<string,vector<int> > & taskspec, map<string, string> & tasktype, map<string,vector<vector<int> > > & taskAct){
    string test_file1;
    // BCET, WECT, BCRT, WCRT
    test_file1 = "/Users/plassart/BackupInria/WORKSPACEInria/these/TRACES/20120502_Trace-Packet/pycpa-trace/trace_extraction/results/93_02_1-truncated/intermediateFiles/results_trace_extraction.csv";
    taskspec = TaskET_RT (test_file1.c_str(), 1);
    
    // cyclique, spontaneous, non cyclique.
    test_file1 = "/Users/plassart/BackupInria/WORKSPACEInria/these/TRACES/20120502_Trace-Packet/pycpa-trace/trace_extraction/daimler-data/93_02_1-truncated/ObjectList.csv";
    tasktype = Task_type (test_file1.c_str(), 1);
    
    //        // Print
    //        for (map<string,vector<int> > ::iterator it=taskspec.begin(); it!=taskspec.end(); ++it)
    //                cout << it->first << ": " << it-> second << endl;
    //        for (map<string,string> ::iterator it=tasktype.begin(); it!=tasktype.end(); ++it)
    //                cout << it->first << ": " << it-> second << endl;
    
    // Activation Date
    string Genpath = "/Users/plassart/BackupInria/WORKSPACEInria/these/TRACES/20120502_Trace-Packet/pycpa-trace/trace_extraction/results/93_02_1-truncated/intermediateFiles/act/", extension = ".csv";
    for (map<string,vector<int> > ::iterator it=taskspec.begin(); it!=taskspec.end(); ++it)
        taskAct[it->first] = ActivationTimeList((Genpath + it->first + extension).c_str(),1);
    
    return 0;
}

int ParcoursJob(vector<int> & JobList, vector<int> & JobValues, vector<int> & JobSet, int N, vector<int> & listeSize, vector<int> & listeDeadline, vector<int> deadline) {
    if (N!=0) {
        for (int i=0; i<JobSet.size(); i++) {
            JobList.push_back(JobSet[i]);
            JobValues.push_back(listeSize[JobSet[i]]); JobValues.push_back(listeDeadline[JobSet[i]]);
            deadline.push_back(listeDeadline[JobSet[i]]);
            int value = JobSet[i];
            //                        cout << "value " << value << endl;
            JobSet.erase(JobSet.begin()+i);
            ParcoursJob(JobList,JobValues,JobSet, N-1,listeSize,listeDeadline,deadline);
            deadline.pop_back();
            JobValues.pop_back(); JobValues.pop_back();
            JobList.pop_back();
            JobSet.insert(JobSet.begin()+i,value);
            //                        Affiche(JobSet); cout << endl;
            //                        cout << "test " << endl;
        }
    } else {
        double t = *max_element(deadline.begin(), deadline.end()) / std::accumulate(JobValues.begin(), JobValues.end(), JobValues[0], pgcd);
        //                cout << "dealdine " << endl;
        //                Affiche(deadline); cout << endl;
        //                Affiche(JobValues); cout << endl;
        //                Affiche(JobList); cout << endl;
        //                if (std::accumulate(JobValues.begin(), JobValues.end(), JobValues[0], pgcd) != 1)
        //                        cout << "ok " << endl;
        //                cout << "PGCD: " << std::accumulate(JobValues.begin(), JobValues.end(), JobValues[0], pgcd) << endl;
        //                cout << "Maxdeadline: " << *max_element(deadline.begin(), deadline.end()) << endl;
        //                cout << t << endl;
        if (t <= 5) {
            Affiche(JobList); cout << endl;
            Affiche(JobValues); cout << endl;
            Affiche(deadline); cout << endl;
            cout << "Ok une combinaison " << endl;
            return (int)t;
        }
        
    }
    return 0;
}

/***
 ** déterminer les deadlines et tailles réduites entières pour la résolution MDP
 **
 ***/
vector<double> MapSizeDeadlineMDP(int maxd,int maxc, vector<int> & listeDeadline, vector<int> & listeSize, map<int,int> & ReduceDeadlineInteger, map<int,int> &ReduceSizeInteger, map<int,int> & listeD, map<int,int> & listeC) {
    
    // Deadline part
    int sizeDeadlineWindow = ceil(*max_element(listeDeadline.begin(), listeDeadline.end())/maxd);
    vector<int> DeadlineFix; DeadlineFix.push_back(0);
    for (int i=0; i<maxd-1; i++)
        DeadlineFix.push_back((i+1)*sizeDeadlineWindow);
    DeadlineFix.push_back(*max_element(listeDeadline.begin(), listeDeadline.end()));
    
    for (int i=0; i<listeDeadline.size(); i++) {
        for (int j=0; j<(int)(DeadlineFix.size())-1; j++) {
            if (DeadlineFix[j] < listeDeadline[i] && listeDeadline[i]<=DeadlineFix[j+1]) {
                ReduceDeadlineInteger[listeDeadline[i]] = j+1;
                break;
            }
        }
    }
    
    // Size part
    map<int,double> ReduceSizeDouble;
    // listeSizeReduit = schift due to scaling deadline
    for (int i=0; i<listeSize.size(); i++)
        ReduceSizeDouble[listeSize[i]] = (double)listeSize[i]/sizeDeadlineWindow;
    double sizeSizeWindow = max_map_element(ReduceSizeDouble)->second / maxc; // scaling of size scaling
    // Regroupement des taches par pool de taches en fonction de leur taille
    for (map<int,double>::iterator it = ReduceSizeDouble.begin(); it != ReduceSizeDouble.end(); it++) {
        for (int j=0; j<maxc; j++) {
            if (sizeSizeWindow*j < it->second && it->second <= sizeSizeWindow*(j+1)) {
                ReduceSizeInteger[it->first] = j+1;
                break;
            }
        }
    }
    // Liste des tailles possibles et des deadlines possible
    // entier donc prend l'entier supérieur
    for (int i=1; i<maxd+1; i++)
        listeD[i] = ceil(sizeDeadlineWindow)*i;
    // entier donc prend entier supérieur
    for (int i=1; i<maxc+1; i++)
        listeC[i] = ceil(sizeDeadlineWindow*sizeSizeWindow)*i;
    
    vector<double> factor; factor.push_back((double)sizeDeadlineWindow);factor.push_back(sizeSizeWindow);
    return factor;
}
// Form the value of the MDP, determine the real value to apply online on the processor with rescaling
// Même facteur pour size et speed
int RealValueSize(int sizeMDP, vector<double> & factorReduce) {
    return ceil((double)sizeMDP*factorReduce[0]*factorReduce[1]);
}
// Shift from MDP to real value deadline
int RealValueDeadline(int deadlineMDP, vector<double> & factorReduce) {
    return ceil((double)deadlineMDP*factorReduce[0]);
}


int AnalyseTraces(map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger, map<int,int> & listeD, map<int,int> & listeC, int maxd, int maxc) {
    // TRACES Daimler
    map<string,vector<int> > taskspec;
    map<string, string> tasktype;
    map<string,vector<vector<int> > > taskAct;
    Output_values(taskspec,tasktype,taskAct);
    
    // Create for each task type (cyclic, sporadic...) the list of the task specification
    map<string,vector<int> > spontanX,cyclicIfActiveX,cyclicAndSpontanWithDelay,cyclicWithRepeatOnDemand,cyclicX;
    for (map<string,string> ::iterator it=tasktype.begin(); it!=tasktype.end(); ++it) {
        if (taskspec.find(it->first) != taskspec.end()) {
            if (!(taskspec[it->first].empty())) {
                if (it->second == "spontanX") {
                    spontanX[it->first] = taskspec[it->first];
                } else if (it->second == "cyclicIfActiveX") {
                    cyclicIfActiveX[it->first] = taskspec[it->first];
                } else if (it->second == "cyclicAndSpontanWithDelay") {
                    cyclicAndSpontanWithDelay[it->first] = taskspec[it->first];
                } else if (it->second == "cyclicWithRepeatOnDemand") {
                    cyclicWithRepeatOnDemand[it->first] = taskspec[it->first];
                } else if (it->second == "cyclicX") {
                    cyclicX[it->first] = taskspec[it->first];
                }
            }
        }
    }
    
    double AccelerationDateArrivee = 100;
    // Create list of (ri,taskstring), order by date / With taskstring => acces au ET, RT
    map<int,string> ArrivalDate;
    map<string,vector<int> > ensembletache = cyclicX; ensembletache.insert(spontanX.begin(),spontanX.end());
    map<string,vector<int> > StudiedTask = ensembletache; //spontanX
    cout << "nombre de taches: " << StudiedTask.size() << endl;
    vector<int> listeSize, listeDeadline;
    vector<string> listeTache;
    double MultiplicationFactorBCRT = 1.5;
    // List arrival dates for all tasks in StudiedTask
    for (map<string,vector<int> > ::iterator it=StudiedTask.begin(); it!=StudiedTask.end(); ++it) {
        for (vector<int> ::iterator it2=taskAct[it->first][0].begin(); it2!=taskAct[it->first][0].end(); ++it2)
            ArrivalDate[*it2] = it->first;
        listeSize.push_back(it->second[6]); // WCET
        listeDeadline.push_back(it->second[7] * MultiplicationFactorBCRT); // BCRT*1.5
        if (it->second[6]>it->second[7] * MultiplicationFactorBCRT)
            cout << "STOP WCET>BCRT*" << MultiplicationFactorBCRT << endl;
        listeTache.push_back(it->first);
    }
    
    
    sort(listeSize.begin(),listeSize.end());
    sort(listeDeadline.begin(),listeDeadline.end());
    
    cout << "liste BCET: "; Affiche(listeSize); cout << endl;
    cout << "PGCD BCET = " << std::accumulate(listeSize.begin(), listeSize.end(), listeSize[0], pgcd) << endl;
    cout << "liste WCRT: "; Affiche(listeDeadline); cout << endl;
    cout << "PGCD WCRT = " << std::accumulate(listeDeadline.begin(), listeDeadline.end(), listeDeadline[0], pgcd) << endl;
    vector<int> listebroui = listeSize;
    listebroui.insert(listebroui.end(), listeDeadline.begin(), listeDeadline.end());
    cout << "PGCD general = " << std::accumulate(listebroui.begin(), listebroui.end(), listebroui[0], pgcd) << endl;
    
    //        map<int,int> ReduceDeadlineInteger,ReduceSizeInteger; // Associe taille réelle à taille fictive
    vector<double> factorReduce = MapSizeDeadlineMDP(maxd,maxc,listeDeadline, listeSize, ReduceDeadlineInteger, ReduceSizeInteger,listeD,listeC);
    for (int i=0; i<maxc; i++)
        cout << "test real value Size " << i+1 << " => " << RealValueSize(i+1,factorReduce) << endl;
    for (int i=0; i<maxd; i++)
        cout << "test real value Deadline " << i+1 << " => " << RealValueDeadline(i+1,factorReduce) << endl;
    
    // Check the case when jobs execution are crossing
    int executiontime,pexecutiontime=0, prec=0, responsetime,pr=0;
    for (map<int,string> ::iterator it=ArrivalDate.begin(); it!=ArrivalDate.end(); ++it) {
        executiontime = taskspec[it->second][6]; // WCET
        responsetime = taskspec[it->second][7]*MultiplicationFactorBCRT; // BCRT // * 1.1
        if (prec > it->first+executiontime)
            cout << prec-pexecutiontime << "," << pexecutiontime << "," << pr << " overlapping: " << it->first << "," << executiontime << "," << responsetime << endl;
        prec = it->first+executiontime;
        pexecutiontime = executiontime;
        pr = responsetime;
    }
    
    // @DONE Creation de la liste de job (r,c,d)
    for (map<int,string> ::iterator it=ArrivalDate.begin(); it!=ArrivalDate.end(); ++it) {
        JobsList[ceil((double)it->first/(double)AccelerationDateArrivee)].push_back(ceil((double)(it->first - min_map_element(ArrivalDate)->first)/(double)AccelerationDateArrivee)); // Add ArrivalDate relative
        JobsList[ceil((double)it->first/(double)AccelerationDateArrivee)].push_back(taskspec[it->second][6]); // Add WCET_i
        JobsList[ceil((double)it->first/(double)AccelerationDateArrivee)].push_back(taskspec[it->second][7]*MultiplicationFactorBCRT); // Add deadline = BCRT_i * 1.5
    }
    cout << "==> " << ceil((double)(min_map_element(ArrivalDate)->first - min_map_element(ArrivalDate)->first)/(double)AccelerationDateArrivee) << " to " <<  ceil((double)(max_map_element(ArrivalDate)->first - min_map_element(ArrivalDate)->first)/(double)AccelerationDateArrivee) << endl;
    
    // Pas de temps considéré min(min(WCET), min(BCRT))
    vector<double> ToMinimize {(double)min_element(listeC.begin(),listeC.end())->second,(double)min_element(listeD.begin(),listeD.end())->second};
    int TimeStepArrivalDate = (int)(*min_element(ToMinimize.begin(), ToMinimize.end()));
    cout << "timestep arrival: " << TimeStepArrivalDate << endl;
    
    //        // Complete list with di (ri,ci,di)
    //        // Affichage des 100 premiers jobs uniquement
    //        // @TODO apprentissage sur ce set de job
    //        int iav=0;
    //        for (map<int,vector<int> > ::iterator it=JobsList.begin(); it!=JobsList.end(); ++it) {
    //                cout << it->second[0] << endl;
    //                if (iav==50) {
    //                        break;
    //                }
    //                iav++;
    //        }
    
    //        // @TODO ??? utilisation de l'apprentissage sur ce set de 50 jobs pour tester
    //        vector<int> joblist, jobChoisi;
    //        int nbreJobAChoisirA = 4;
    //        int r;
    //        while (nbreJobAChoisirA > 0) {
    //                r = *select_randomly(joblist.begin(), joblist.end());
    //                jobChoisi.push_back(r);
    //                joblist.erase(joblist.begin(),joblist.begin()+1);
    //        }
    //
    //        std::accumulate(listeSize.begin(), listeSize.end(), listeSize[0], pgcd);
    
    //        vector<int> JobList,JobValues, deadline;
    //        int nbreJobAChoisir = 2;
    //        vector<int> JobSet(listeTache.size());//listeTache
    //        cout << "taille: " << listeTache.size() << endl;
    //        std::iota (JobSet.begin(),JobSet.end()+10,0);
    
    // @TODO Appel de la fonction d'apprentissage (à adapter) avec:
    // JobsList = (arrival rate,WCET,BCRT*1.5); map<int,string>, Attention passer de string à int
    // ReduceDeadlineInteger,ReduceSizeInteger; map<int,int>
    
    cout << "FIN analyse de traces " << endl;
    cout << endl;
    return TimeStepArrivalDate;
}

//        listeDeadline[0] = 100;
//        listeDeadline[2] = 200;
//        listeDeadline[3] = 50;
//        listeDeadline[6] = 150;
//
//        listeSize[0] = 200;
//        listeSize[2] = 200;
//        listeSize[3] = 300;
//        listeSize[6] = 500;

//        Affiche(JobSet); cout << endl;
//        Affiche(listeSize); cout << endl;
//        Affiche(listeDeadline); cout << endl;

//        /***
//         ** function qui permet de trouve nbreJobAChoisir taches
//         ** qui ont un facteur de proportionalité tel que maxdeadline <= 5
//         ***/
//        ParcoursJob(JobList, JobValues, JobSet, nbreJobAChoisir,listeSize, listeDeadline, deadline);



