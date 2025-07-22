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

vector<vector<int> > ActivationTimeList (const char *s, int numTask);

map<string,vector<int> > TaskET_RT (const char *s, int numTask);

map<string, string> Task_type (const char *s, int numTask);

int Output_values (map<string,vector<int> > & taskspec, map<string, string> & tasktype, map<string,vector<vector<int> > > & taskAct);

#endif /* parserTraces_hpp */
