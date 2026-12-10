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
#include <random>
#include <boost/functional/hash.hpp>
#include <unordered_map>

template<typename T>
struct hash {
    std::size_t operator()(T const&) const;
};

vector<vector<int> > simulation_job_generale_mersennetwister(mt19937 & generator,uniform_real_distribution<double> & dis, map<int,vector<Job> > & matrix_job, int max_size,int max_deadline,int max_period, int T);
int Changement_Etat_Espace_Compact(vector<int> etat_prec, vector<int> & etat_suiv, int vitesse_courante, int ct, int dt);

int calcul_OA_espace_compact(vector<int> & etat);
int calcul_OA_espace_gen(vector<int> & etat);

#endif /* Learning_hpp */
