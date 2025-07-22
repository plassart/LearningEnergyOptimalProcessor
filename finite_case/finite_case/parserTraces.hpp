//
//  parserTraces.hpp
//  finite_case
//
//  Created by Stéphan on 27/03/2020.
//  Copyright © 2020 Stéphan. All rights reserved.
//

#ifndef parserTraces_hpp
#define parserTraces_hpp

#include <stdio.h>
#include <cstring>
#include <stdlib.h>
#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <algorithm>
#include <map>

using namespace std;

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

vector<vector<int> > ActivationTimeList (const char *s, int numTask);

map<string,vector<int> > TaskET_RT (const char *s, int numTask);

map<string, string> Task_type (const char *s, int numTask);

int Output_values (map<string,vector<int> > & taskspec, map<string, string> & tasktype, map<string,vector<vector<int> > > & taskAct);

int RealValueSize(int sizeMDP, vector<double> & factorReduce);
int RealValueDeadline(int deadlineMDP, vector<double> & factorReduce);

int AnalyseTraces(map<int,vector<int> > & JobsList, map<int,int> & ReduceDeadlineInteger, map<int,int> & ReduceSizeInteger, map<int,int> & listeD, map<int,int> & listeC, int maxd, int maxc);

#endif /* parserTraces_hpp */
