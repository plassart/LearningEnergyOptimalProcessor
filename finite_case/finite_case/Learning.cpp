//
//  Learning.cpp
//  finite_case
//
//  Created by Stéphan on 02/10/2018.
//  Copyright © 2018 Stéphan. All rights reserved.
//

#include "Learning.hpp"

// CAS GENERAL : vecteur de la forme (w1,w2,...,w\Delta)
int Calcul_etat_suivant_espace_general(int indice_etat_prec, int deadline_tache, int taille_tache, int vitesse_pas_prec, vector<vector<int> > & espace_detat_init,vector<int> & VitesseMin, vector<int> & VitesseMax, vector<vector<double> > & Energie, vector<vector<double> > & Matrice_transition, int max_deadline, int max_vitesse) {
    vector<int> etat_prec = espace_detat_init.at(indice_etat_prec); vector<int> etat_suiv; int indice_sortie;
    
    for (int i=1; i < etat_prec.size(); i++) {
        if (etat_prec[i] > 0) {
            etat_suiv.push_back(etat_prec[i]);
        } else {
            etat_suiv.push_back(0);
        }
    }
    etat_suiv.push_back(etat_prec[etat_prec.size()-1]);
    etat_suiv = etat_suiv - vitesse_pas_prec;
    for (int i=0; i< etat_suiv.size(); i++) {
        if (etat_suiv[i] < 0)
            etat_suiv[i] = 0;
    }
    for (int i = deadline_tache-1; i<etat_suiv.size(); ++i)
        etat_suiv[i] += taille_tache;
    
    // etat_suiv est un etat et il faut le rechercher dans la liste
    std::vector<vector<int> >::iterator it = find(espace_detat_init.begin(),espace_detat_init.end(), etat_suiv);
    indice_sortie = (int)(distance(espace_detat_init.begin(),it));
    return(indice_sortie);
}

/***********************************************************************************************/
vector<vector<int> > simulation_job_generale_mersennetwister(mt19937 & generator,uniform_real_distribution<double> & dis, map<int,vector<Job> > & matrix_job, int max_size,int max_deadline,int max_period, int T) {
    vector<vector<int> > sortie_simulation_job;
    vector<int> sortie_taille, sortie_deadline;
    double somme=0, nbre_alea=0;
    int taille=0, deadline=0,period;
    bool sortie_bcl= false;
    
    // Dans matrix_job tjs rangé dans le même ordre
    for (int t=0; t<T; t++) {
        // CAS MERSENNE TWISTER
        nbre_alea = dis(generator);
        for (int offset=0; offset<matrix_job.size(); offset++) {
            somme=0;
            for (int j=0; j<matrix_job[offset].size(); j++) {
                period = matrix_job[offset][j].period;
                somme+=matrix_job[offset][j].arrival_rate;
                if ((t-offset)%period == 0) {
                    if (somme>=nbre_alea) {
                        taille= matrix_job[offset][j].taille;
                        deadline= matrix_job[offset][j].deadline;
                        sortie_bcl=true;
                        break;
                    }
                }
            }
            if (sortie_bcl) {
                sortie_bcl=false;
                break;
            }
        }
        sortie_taille.push_back(taille); sortie_deadline.push_back(deadline);
        somme=0;taille=0;deadline=0;
    }
    sortie_simulation_job.push_back(sortie_taille); sortie_simulation_job.push_back(sortie_deadline);
    return sortie_simulation_job;
}

/********************************************************************************/
/**** calcul OA pour espace detat compact (saut_i,d_)    ************************/
/*** Entrée: Etat                                                             ***/
/*** Sortie: vitesse AO entière (partie entière supérieur)                    ***/
/********************************************************************************/
int calcul_OA_espace_compact(vector<int> & etat) {
    vector<double> pente(1,0); // Remarque taille de letat toujours pair par construction
    double somme=0;
    for (int i=0; i<etat.size(); i++) {
        somme += (double)etat[i];
        if (etat[i]!=0)
            pente.push_back(somme/(double)(etat[i+1]));
        i++;
    }
    return ceil(*max_element(pente.begin(), pente.end()));
}

int calcul_OA_espace_gen(vector<int> & etat) {
    vector<double> pente(1,0); // Remarque taille de letat toujours pair par construction
    for (int i=0; i<etat.size(); i++) {
        if (etat[i]!=0)
            pente.push_back((double)(etat[i])/(i+1));
    }
    return ceil(*max_element(pente.begin(), pente.end()));
}

/********************************************************************************/
/**** Changment detat pour espace detat compact (saut_i,d_i)    ******************/
/*** Entrée: Etat vector<int>, job arrivee et vitesse                         ***/
/*** Sortie: Etat suivant vector<int>                                         ***/
/********************************************************************************/
int Changement_Etat_Espace_Compact(vector<int> etat_prec, vector<int> & etat_suiv, int vitesse_courante, int ct, int dt) {
    
    // @DONE -1 deadline, - vitesse_courante
    int vitesse = vitesse_courante; int vitesse_prec = vitesse;
    
    for (int i=0; i<etat_prec.size(); i++) {
        // Shift deadline
        etat_prec[i+1]=etat_prec[i+1]-1;
        // Shift taille
        vitesse = vitesse - etat_prec[i];
        if (vitesse>=0) {
            // Supprime les pas devenu nul
            etat_prec.erase(etat_prec.begin()+i, etat_prec.begin()+i+2);
            i-=2;
        } else if (vitesse_prec>0) {
            // Cas une partie du saut executé
            etat_prec[i]=etat_prec[i] - vitesse_prec;
        }
        vitesse_prec = vitesse;
        i++;
    }
    // @DONE Parcours le vecteur et rajoute ct, dt au bon endroit
    bool finish = false;
    if (ct!=0) {
        for (int i=0; i<etat_prec.size(); i++) {
            if (etat_prec[i+1]==dt) {
                etat_prec[i] += ct; // Augmentation d'un saut
                finish = true;
                break;
            } else if (etat_prec[i+1]>dt) {
                etat_prec.emplace(etat_prec.begin()+i, ct); // Rajout d'un nveau saut
                etat_prec.emplace(etat_prec.begin()+i+1, dt);
                finish = true;
                break;
            }
            i++;
        }
        if (!finish) {
            etat_prec.push_back(ct); etat_prec.push_back(dt);
        }
    }
    if (etat_prec.empty()) {
        etat_prec.push_back(0); etat_prec.push_back(0);
    }
    etat_suiv = etat_prec;
    return 0;
}
