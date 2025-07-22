//
//  parserTraces.cpp
//  finite_case
//
//  Created by Stéphan on 27/03/2020.
//  Copyright © 2020 Stéphan. All rights reserved.
//

#include "parserTraces.hpp"
#include "backward_resolution.hpp"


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
template<typename T>
typename T::iterator min_map_element(T& m)
{
        return min_element(m.begin(), m.end(), [](typename T::value_type& l, typename T::value_type& r) -> bool { return l.first < r.first; });
}
template<typename T>
typename T::iterator max_map_element(T& m)
{
        return min_element(m.begin(), m.end(), [](typename T::value_type& l, typename T::value_type& r) -> bool { return l.first > r.first; });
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
        test_file1 = "/Users/stephan/WORKSPACE/these/TRACES/20120502_Trace-Packet/pycpa-trace/trace_extraction/results/93_02_1-truncated/intermediateFiles/results_trace_extraction.csv";
        taskspec = TaskET_RT (test_file1.c_str(), 1);
        
        // cyclique, spontaneous, non cyclique.
        test_file1 = "/Users/stephan/WORKSPACE/these/TRACES/20120502_Trace-Packet/pycpa-trace/trace_extraction/daimler-data/93_02_1-truncated/ObjectList.csv";
        tasktype = Task_type (test_file1.c_str(), 1);
        
        //        // Print
        //        for (map<string,vector<int> > ::iterator it=taskspec.begin(); it!=taskspec.end(); ++it)
        //                cout << it->first << ": " << it-> second << endl;
        //        for (map<string,string> ::iterator it=tasktype.begin(); it!=tasktype.end(); ++it)
        //                cout << it->first << ": " << it-> second << endl;
        
        // Activation Date
        string Genpath = "/Users/stephan/WORKSPACE/these/TRACES/20120502_Trace-Packet/pycpa-trace/trace_extraction/results/93_02_1-truncated/intermediateFiles/act/", extension = ".csv";
        for (map<string,vector<int> > ::iterator it=taskspec.begin(); it!=taskspec.end(); ++it)
                taskAct[it->first] = ActivationTimeList((Genpath + it->first + extension).c_str(),1);
        
        return 0;
}

int AnalyseTraces() {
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
        
        // Create list of (ri,taskstring), order by date / With taskstring => acces au ET, RT
        map<int,string> ArrivalDate;
        map<string,vector<int> > StudiedTask = spontanX;
        // List arrival dates for all tasks in StudiedTask
        for (map<string,vector<int> > ::iterator it=StudiedTask.begin(); it!=StudiedTask.end(); ++it) {
                for (vector<int> ::iterator it2=taskAct[it->first][0].begin(); it2!=taskAct[it->first][0].end(); ++it2)
                        ArrivalDate[*it2] = it->first;
        }
        
        // Cross the jobs
        int executiontime,deadlinetime,responsetime;
        for (map<int,string> ::iterator it=ArrivalDate.begin(); it!=ArrivalDate.end(); ++it) {
                //                cout << it->first << ": " << it->second << " : " << taskspec[it->second] << endl;
                executiontime = taskspec[it->second][5]; // BCET
                responsetime = taskspec[it->second][7]; // WCET
                //                cout << executiontime << ": "<< responsetime << endl;
        }
        cout << "==> " << min_map_element(ArrivalDate)->first << " to " <<  max_map_element(ArrivalDate)->first << endl;
        
        // Depart time from 0
        map<int,vector<int> > JobsList;
        for (map<int,string> ::iterator it=ArrivalDate.begin(); it!=ArrivalDate.end(); ++it) {
                JobsList[it->first].push_back(it->first - min_map_element(ArrivalDate)->first); // Add ArrivalDate relative
                JobsList[it->first].push_back(taskspec[it->second][5]); // Add BCET_i
                JobsList[it->first].push_back(taskspec[it->second][8]*1.1); // Add deadline = WCRT_i * 1.1
        }
        
        
        // Complete list with di (ri,ci,di)
        // Affichage des 100 premiers jobs uniquement
        // @TODO apprentissage sur ce set de job
        int iav=0;
        for (map<int,vector<int> > ::iterator it=JobsList.begin(); it!=JobsList.end(); ++it) {
                cout << it->second[0] << endl;
                if (iav==50) {
                        break;
                }
                iav++;
        }
        
        // @TODO utilisation de l'apprentissage sur ce set de 50 jobs pour tester
        
        cout << endl;
        return 0;
}



