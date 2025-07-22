//
//  Learning.cpp
//  finite_case
//
//  Created by Stéphan on 02/10/2018.
//  Copyright © 2018 Stéphan. All rights reserved.
//

#include "backward_resolution.hpp"
#include "Learning.hpp"
#include "output_R.hpp"

#include <algorithm>
#include <iterator>
#include <list>
#include <math.h>
#include <cmath>
#include <assert.h>
#include <iostream>
#include <functional>
#include <string>

#include <boost/functional/hash.hpp>
#include <boost/numeric/ublas/matrix.hpp>
#include <boost/numeric/ublas/io.hpp>
#include <boost/qvm/mat_operations.hpp>
#include <boost/numeric/ublas/vector.hpp>
#include <boost/numeric/ublas/vector_proxy.hpp>
#include <boost/numeric/ublas/triangular.hpp>
#include <boost/numeric/ublas/lu.hpp>
//#include <Eigen/QR>

/***************************************************************************************************/
/*** Creation au fur et a mesure lors de l'apprentissage avec seulement comme choix sOA et sOA+1 ***/
/*** Vitesses Possibles (2: sOA et sOA+1)                                                        ***/
/*** Vecteur d'energie                                                                           ***/
/*** Matrice de Proba (nbre_passage)                                                             ***/
/*** Rajout dans VitesseMin et VitesseMax                                                        ***/
/*** Espace_detat_reduit_appris deja rempli                                                      ***/
/***************************************************************************************************/
int Ajout_vitesse_et_Energie_cas_restreintOAPlus1(vector<int> & VitesseMin, vector<int> & VitesseMax, vector<vector<double> > & Energie, vector<vector<int> > & nbre_passage, int indice_etat_suivant_reduit, int max_vitesse, vector<vector<int> > & Espace_detat_reduit_appris, int max_deadline) {
        vector<double> borne_inf_vitesse;
        vector<int> Etat_courant_reduit = Espace_detat_reduit_appris[indice_etat_suivant_reduit];
        int borneInfVitesse = calcul_vitesse_OA(Etat_courant_reduit);
        int arret = min(Etat_courant_reduit[(int)Etat_courant_reduit.size()-1],borneInfVitesse+1);  // vitesse < w(Delta) et < sOA + 1
        
        //        // @TODO Tester sur s_OA, s_OA+1 et S_OA+2
        //        arret = min(Etat_courant_reduit[(int)Etat_courant_reduit.size()-1],borneInfVitesse+2);  // vitesse < w(Delta) et < sOA + 1
        //        arret = min(arret, borneInfVitesse+1);
        
        //        // CAS tests de toutes les vitesses supérieur à OA
        //        arret = min(Etat_courant_reduit[(int)Etat_courant_reduit.size()-1],max_vitesse);  // vitesse < w(Delta) et < smax
        
        // CAS faisabilité non respecté du à vitesse trop faible
        if (Etat_courant_reduit[0]>arret) {
                borneInfVitesse=+INFINITY;arret=+INFINITY;
        }
        
        VitesseMin.push_back(borneInfVitesse); VitesseMax.push_back(arret);
        
        // Creation de l'energie pour Energie
        vector<double> energieAdd;
        for (int i=borneInfVitesse; i<=arret;i++)
                energieAdd.push_back(0);
        Energie.push_back(energieAdd);
        
        // Creation du nombre de passage dans l'etat
        vector<int> nbre; nbre.push_back(0);
        nbre_passage.push_back(nbre);
        
        return 1;
}

// Permet de remplir le vecteur VitesseMin et VitesseMax à l'indice d'état correspondant; Permet aussi de remplir la "matrice d'énergie" en fonction du nombre de vitesse disponible, initialisation à 0
// Sur l'espace detat general et no reduit, \ie [w(1),...,w(\Delta)]
int Ajout_vitesse_et_Energie_BIS(vector<int> & VitesseMin, vector<int> & VitesseMax, vector<vector<double> > & Energie, vector<vector<int> > & nbre_passage, int indice_etat_suivant_reduit, int max_vitesse, vector<vector<int> > & Espace_detat_reduit_appris, int max_deadline) {
        vector<double> borne_inf_vitesse;
        vector<int> Etat_courant_reduit = Espace_detat_reduit_appris[indice_etat_suivant_reduit];
        
        //        for (int i = 0;i < (int)(Etat_courant_reduit.size()); i++) {
        //                borne_inf_vitesse.push_back(ceil((double)Etat_courant_reduit[i]/(double)(i+1))); // VITESSE MINIMALE : première vitesse supérieure à w(i)/i
        //        }
        //        //borne_inf_vitesse.push_back(ceil((double)Etat_courant_reduit[Etat_courant_reduit.size()-1]/(double)max_deadline)); // VITESSE MINIMALE : première vitesse supérieure à w(i)/i
        //        int borneInfVitesse = *max_element(borne_inf_vitesse.begin(), borne_inf_vitesse.end());  // Vitesse maximale que l'on doit réaliser pour que ce soit réalisable
        
        // VITESSE MINIMALE : première vitesse supérieure à w(i)/i correspond à la vitesse de OA
        int vitesse_OA = calcul_vitesse_OA(Etat_courant_reduit);
        int borneInfVitesse = vitesse_OA;
        
        // Test sur les vitesse scomprises entre vOA et vOA+1
        //        int vitesseOAPlus = borneInfVitesse+1;
        max_vitesse = borneInfVitesse+1;
        
        int arret = min(Etat_courant_reduit[Etat_courant_reduit.size()-1],max_vitesse);  // vitesse < w(Delta) et < Vmax
        // arret = min(arret,etat_courant[etat_courant.size()-1]);  // vitesse < w(k) dans le cas reduit
        // borneInfVitesse = min(borneInfVitesse,arret); // borneInfVitesse < arret, par def
        
        // VITESSE MINIMALE supéreiur à w(1) et non à w(i)/i
        // Utilisé dans le cas ou l'espace detat est donné et que l'on ne veut pas claculer
        borneInfVitesse=Etat_courant_reduit[0];
        if (borneInfVitesse>arret) {
                borneInfVitesse=+INFINITY;arret=+INFINITY;
        }
        //@TODO minimiser la taille des vitesses maximales pour diminuer la taille max; Restreint par exemple au choix de 5 Vitesses
        // arret = min(arret, borneInfVitesse+1);
        
        // CAS OA mis en dur
        bool Only_OA=false;
        if (Only_OA) {
                borneInfVitesse=vitesse_OA; arret = vitesse_OA;
        }
        
        borneInfVitesse = (int)calcul_vitesse_OA(Espace_detat_reduit_appris[indice_etat_suivant_reduit]);
        VitesseMin.push_back(borneInfVitesse); VitesseMax.push_back(arret);
        
        // Creation de l'energie pour Energie
        vector<double> energieAdd;
        for (int i=borneInfVitesse; i<=arret;i++) {
                energieAdd.push_back(0);
        }
        Energie.push_back(energieAdd);
        
        // Creation du nombre de passage dans l'etat
        vector<int> nbre; nbre.push_back(0);
        nbre_passage.push_back(nbre);
        
        return 1;
}
// INITIALISATION DE Q, MAtrice de Qlearning, 0 ou a^3
int InitialiseQ_Matrice_dapprentissage_BIS(int max_vitesse,vector<vector<int>> & Espace_detat_reduit_appris, vector<int> & VitesseMin, vector<int> & VitesseMax, vector<vector<double>> & Energie, vector<vector<int> > & nbre_passage_BIS, int max_deadline) {
        // Initialiser la matrice de Qleanring, les VitesseMin et les VitesseMax
        vector<int> Etat0;
        for (int i=0; i<max_deadline; i++) {
                Etat0.push_back(0);
        }
        Espace_detat_reduit_appris.push_back(Etat0);
        Ajout_vitesse_et_Energie_BIS(VitesseMin, VitesseMax,Energie,nbre_passage_BIS, 0, max_vitesse, Espace_detat_reduit_appris, max_deadline);
        //        
        //        vector<double> test2;
        //        for (int i=0; i<Espace_detat_reduit_appris.size(); i++) {
        //                for (int i2=VitesseMin[i]; i2<=VitesseMax[i];i2++) {
        //                        //                        test2.push_back(cout_nrj((double)i2,max_vitesse));
        //                        test2.push_back(0);
        //                }
        //                Energie.push_back(test2); test2.clear();
        //        }
        return 0;
}

// Permet de remplir le vecteur VitesseMin et VitesseMax à l'indice d'état correspondant; Permet aussi de remplir la "matrice d'énergie" en fonction du nombre de vitesse disponible, initialisation à 0
int Ajout_vitesse_et_Energie(vector<int> & VitesseMin, vector<int> & VitesseMax, vector<vector<double> > & Energie, vector<vector<double> > & Matrice_transition, int indice_etat_suivant_reduit, int max_vitesse, vector<vector<int> > & Espace_detat_reduit_appris, int max_deadline) {
        vector<double> borne_inf_vitesse;
        vector<int> Etat_courant_reduit = Espace_detat_reduit_appris[indice_etat_suivant_reduit];
        /************ Borne des vitesses possibles ************/
        for (int i = 0;i < (int)(Etat_courant_reduit.size()); i++) {
                //                if (Etat_courant_reduit[i]==0 || Etat_courant_reduit[i+1]==0) {
                //                        borne_inf_vitesse.push_back(0);
                //                } else {
                //                        //                        addition+=Etat_courant_reduit[i];
                borne_inf_vitesse.push_back(ceil((double)Etat_courant_reduit[i]/(double)(i+1))); // VITESSE MINIMALE : première vitesse supérieure à w(i)/i
                //                }
        }
        //borne_inf_vitesse.push_back(ceil((double)Etat_courant_reduit[Etat_courant_reduit.size()-1]/(double)max_deadline)); // VITESSE MINIMALE : première vitesse supérieure à w(i)/i
        int borneInfVitesse = *max_element(borne_inf_vitesse.begin(), borne_inf_vitesse.end());  // Vitesse maximale que l'on doit réaliser pour que ce soit réalisable
        int vitesse_OA=borneInfVitesse;
        int arret = min(Etat_courant_reduit[Etat_courant_reduit.size()-1],max_vitesse);  // vitesse < w(Delta) et < Vmax
        // arret = min(arret,etat_courant[etat_courant.size()-1]);  // vitesse < w(k) dans le cas reduit
        // borneInfVitesse = min(borneInfVitesse,arret); // borneInfVitesse < arret, par def
        
        // VITESSE MINIMALE supéreiur à w(1) et non à w(i)/i
        borneInfVitesse=Etat_courant_reduit[0];
        if (borneInfVitesse>arret) {
                borneInfVitesse=+INFINITY;arret=+INFINITY;
        }
        // @TODO minimiser la taille des vitesses maximales pour diminuer la taille max; Restreint par exemple au choix de 5 Vitesses
        // arret = min(arret, borneInfVitesse+1);
        
        // CAS OA mis en dur
        bool Only_OA=false;
        if (Only_OA)
                borneInfVitesse=vitesse_OA; arret=vitesse_OA;
        
        VitesseMin.push_back(borneInfVitesse); VitesseMax.push_back(arret);
        
        // Creation de l'energie pour Energie
        vector<double> energieAdd,TransitAdd;
        for (int i=borneInfVitesse; i<=arret;i++)
                energieAdd.push_back(cout_nrj_learning(i, max_vitesse, 0)); // @TODO Attention à revoir nouvelle energie depend de lenergie de la vitesse minimale
        Energie.push_back(energieAdd);
        // Creation de l'energie pour Matrice transition
        for (int i=borneInfVitesse; i<=arret;i++)
                TransitAdd.push_back(0);
        Matrice_transition.push_back(TransitAdd);
        return 1;
}

/*** Energie_res - Energie < epsilon  ***/
bool diff_Qlearning(vector<vector<double> > & Energie,vector<vector<double> > & Energie_res, vector<int> & nbre_passage) {
        vector<double> diff; double epsilon = 0.01; bool res =false;
        
        if (Energie_res.size()>0) {
                for (int i=0; i<Energie_res.size(); i++) {
                        for (int i2=0; i2<Energie_res[i].size(); i2++) {
                                diff.push_back(abs(Energie[i][i2]-Energie_res[i][i2]));
                        }
                }
                for (int d=0; d<diff.size(); d++) {
                        if (diff[d]>epsilon) {
                                res = true;
                                break;
                        }
                }
        } else {
                res=true;
        }
        return res;
}

/*** Energie_res - Energie < epsilon  ***/
bool diff_Qlearning_Appris(vector<vector<double> > & Energie,vector<vector<double> > & Energie_res, vector<int> & nbre_passage, double precision) {
        // Si Aucun etat ajouté
        //        cout << "=========== Energie diff ===========" << endl;
        //        Affiche(Energie); cout << " ====  " << endl;
        if ((int)Energie.size()==(int)Energie_res.size()) {
                for (int i=0; i<Energie.size(); i++) {
                        for (int j=0; j<Energie[i].size(); j++) {
                                //                                cout << abs(Energie[i][j]-Energie_res[i][j]) << endl;
                                if (abs(Energie[i][j]-Energie_res[i][j]) > precision) {
                                        //                                        if (false)
                                        //                                                cout << "value eloigné: " << abs(Energie[i][j]-Energie_res[i][j]) << endl;
                                        return false;
                                }
                        }
                }
                return true;
        } else {
                return false;
        }
}



double calculMinEnergie(int indice_etat_courant_reduit, vector<vector<double> > & Energie, int & vitesse_apprise) {
        //        bool vitesseMajoritaire=false;
        double value; int position;
        //        if (!vitesseMajoritaire) {
        //if (!Energie[indice_etat_suivant_reduit].empty() && indice_etat_suivant_reduit>=(double)(Energie.size())) {
        if (Energie[indice_etat_courant_reduit].empty())
                cout << "test " << endl;
        value = (double)(*min_element(Energie[indice_etat_courant_reduit].begin(), Energie[indice_etat_courant_reduit].end()));
        position = (int)(min_element(Energie[indice_etat_courant_reduit].begin(), Energie[indice_etat_courant_reduit].end())-Energie[indice_etat_courant_reduit].begin());
        vitesse_apprise=position;
        //        } else {
        //                cout << "No energy" << endl;
        //        }
        //        }
        //        } else {
        //                value = (double)(*min_element(Energie[indice_etat_suivant_reduit].begin(), Energie[indice_etat_suivant_reduit].end()));
        //                position = (int)(min_element(Energie[indice_etat_suivant_reduit].begin(), Energie[indice_etat_suivant_reduit].end())-Energie[indice_etat_suivant_reduit].begin());
        //                vitesse_apprise=position;
        //        }
        return value;
}

// Qlearning: Energie[indice_etat_suivant_reduit] = t/(t+1)*Energie[indice_etat_courant_reduit] + 1/(t+1)*();
int Q_learning(bool NoSmooth, int i, bool VitessseMajoritaire, vector<vector<double>> & VitesseEnregistrer ,vector<vector<double> > & Matrice_transition, vector<vector<double> > & Energie, double alpha,int vitesse_entree, int indice_etat_courant_reduit,int indice_etat_suivant_reduit, vector<int> & VitesseMin, vector<int> & VitesseMax, int max_vitesse, vector<vector<int> > & Espace_detat_reduit_appris){
        double gamma =0.9; int vitesse_apprise=0;
        
        // On teste chaque vitesse de vitesseMin à vitesseMax
        double nouvelleEnergie;
        if (NoSmooth) {
                nouvelleEnergie = calculMinEnergie(indice_etat_suivant_reduit, Energie,vitesse_apprise);
        } else {
                nouvelleEnergie = SmoothMinimum_QlearningMatrix(indice_etat_courant_reduit,Energie, VitesseMin,vitesse_apprise);
        }
        if (i>10000 && VitessseMajoritaire) {
                vitesse_apprise = (int)(max_element(VitesseEnregistrer[indice_etat_courant_reduit].begin(), VitesseEnregistrer[indice_etat_courant_reduit].end()) - VitesseEnregistrer[indice_etat_courant_reduit].begin());
                nouvelleEnergie = Energie[indice_etat_suivant_reduit][vitesse_apprise];
        }
        
        Energie[indice_etat_courant_reduit][vitesse_entree-VitesseMin[indice_etat_courant_reduit]] = (1-alpha)*Energie[indice_etat_courant_reduit][vitesse_entree-VitesseMin[indice_etat_courant_reduit]] + alpha*(cout_nrj_learning((double)vitesse_entree,max_vitesse,VitesseMin[indice_etat_courant_reduit])+gamma*nouvelleEnergie);
        
        vitesse_apprise = VitesseMin[indice_etat_suivant_reduit]+vitesse_apprise; // vitesse apprise dépend de la position dans le vecteur d'Energie[w-T=&]
        return vitesse_apprise;
}
int R_learning(vector<vector<double> > & Matrice_transition, vector<vector<double> > & Energie, double alpha,int vitesse_entree, int indice_etat_courant_reduit,int indice_etat_suivant_reduit, vector<int> & VitesseMin, vector<int> & VitesseMax, int max_vitesse, vector<vector<int> > & Espace_detat_reduit_appris, double & average_value_Rleanring) {
        double beta =0.01; int vitesse_apprise=0;int vitesse_ancienne;
        double nouvelleEnergie = calculMinEnergie(indice_etat_suivant_reduit, Energie,vitesse_apprise);
        double reward = cout_nrj((double)vitesse_entree,max_vitesse);
        Energie[indice_etat_courant_reduit][vitesse_entree-VitesseMin[indice_etat_courant_reduit]] = (1-alpha)*Energie[indice_etat_courant_reduit][vitesse_entree-VitesseMin[indice_etat_courant_reduit]] + alpha*(reward - average_value_Rleanring + nouvelleEnergie);
        
        double ancienneEnergie = calculMinEnergie(indice_etat_courant_reduit, Energie,vitesse_ancienne);
        if (Energie[indice_etat_courant_reduit][vitesse_entree-VitesseMin[indice_etat_courant_reduit]] == ancienneEnergie)
                average_value_Rleanring = (1-beta)*average_value_Rleanring + beta*(reward + nouvelleEnergie - ancienneEnergie);
        vitesse_apprise = VitesseMin[indice_etat_suivant_reduit]+vitesse_apprise;
        return vitesse_apprise;
}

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
                if (etat_suiv[i] < 0) {
                        etat_suiv[i] = 0;
                }
        }
        for (int i = deadline_tache-1; i<etat_suiv.size(); ++i) {
                etat_suiv[i] += taille_tache;
        }
        // etat_suiv est un etat et il faut le rechercher dans la liste
        std::vector<vector<int> >::iterator it = find(espace_detat_init.begin(),espace_detat_init.end(), etat_suiv);
        indice_sortie = (int)(distance(espace_detat_init.begin(),it));
        //        if (it==espace_detat_init.end()) {
        //                espace_detat_init.push_back(etat_suiv);
        //                indice_sortie = (int)(espace_detat_init.size())-1;
        //                Ajout_vitesse_et_Energie(VitesseMin, VitesseMax, Energie, Matrice_transition, indice_sortie, max_vitesse, espace_detat_init, max_deadline);
        //        } else {
        //                indice_sortie = (int)(distance(espace_detat_init.begin(),it));
        //        }
        return(indice_sortie);
}

// CAS GENERAL : vecteur de la forme (w1,w2,...,w\Delta)
int Calcul_etat_suivant_espace_general_BIS(int indice_etat_prec, int deadline_tache, int taille_tache, int vitesse_pas_prec, vector<vector<int> > & espace_detat_init,vector<int> & VitesseMin, vector<int> & VitesseMax, vector<vector<double> > & Energie, vector<vector<int> > & nbre_passage, int max_deadline, int max_vitesse, vector<vector<double> > & MinEnergie, vector<vector<double>> & VitesseEnregistrer) {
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
                if (etat_suiv[i] < 0) {
                        etat_suiv[i] = 0;
                }
        }
        for (int i = deadline_tache-1; i<etat_suiv.size(); ++i) {
                etat_suiv[i] += taille_tache;
        }
        
        // etat_suiv est un etat et il faut le rechercher dans la liste
        std::vector<vector<int> >::iterator it = find(espace_detat_init.begin(),espace_detat_init.end(), etat_suiv);
        //        indice_sortie = (int)(distance(espace_detat_init.begin(),it));
        
        if (it==espace_detat_init.end()) {
                espace_detat_init.push_back(etat_suiv); // Ajout du nvel etat créé
                indice_sortie = (int)(espace_detat_init.size())-1;
                // Ajout_vitesse_et_Energie_BIS(VitesseMin, VitesseMax, Energie, nbre_passage, indice_sortie, max_vitesse, espace_detat_init, max_deadline);
                Ajout_vitesse_et_Energie_cas_restreintOAPlus1(VitesseMin, VitesseMax, Energie, nbre_passage, indice_sortie, max_vitesse, espace_detat_init, max_deadline);
                vector<double> MinEnergieAdd; MinEnergieAdd.push_back(0);
                MinEnergie.push_back(MinEnergieAdd);
                vector<double> VitesseEnregistrerAdd; VitesseEnregistrerAdd.push_back(0);
                VitesseEnregistrer.push_back(VitesseEnregistrerAdd);
        } else {
                indice_sortie = (int)(distance(espace_detat_init.begin(),it));
        }
        return(indice_sortie);
}

int Calcul_etat_suivant_espace_general_BISOA(vector<int> & prec,vector<int> & suiv, int deadline_tache, int taille_tache, int vitesse_pas_prec, vector<vector<int> > & espace_detat_init) {
        //        int indice_sortie;
        vector<int> etat_prec = prec;
        vector<int> etat_suiv;
        
        for (int i=1; i < etat_prec.size(); i++) {
                if (etat_prec[i] > 0) {
                        etat_suiv.push_back(etat_prec[i]);
                } else {
                        etat_suiv.push_back(0);
                }
        }
        etat_suiv.push_back(etat_prec[etat_prec.size()-1]);
        etat_suiv = etat_suiv - vitesse_pas_prec;
        for (int i=0; i < etat_suiv.size(); i++) {
                if (etat_suiv[i] < 0) {
                        etat_suiv[i] = 0;
                }
        }
        for (int i = deadline_tache-1; i<etat_suiv.size(); ++i) {
                etat_suiv[i] += taille_tache;
        }
        suiv = etat_suiv;
        return 0;
}


// INITIALISATION DE Q, MAtrice de Qlearning, 0 ou a^3
int InitialiseQ_Matrice_dapprentissage(int max_vitesse,vector<vector<int>> & Espace_detat_reduit_appris, vector<int> & VitesseMin, vector<int> & VitesseMax, vector<vector<double>> & Energie, vector<vector<double> > & Matrice_transition, int max_deadline) {
        // Initialiser la matrice de Qleanring, les VitesseMin et les VitesseMax
        for (int i=0; i<Espace_detat_reduit_appris.size(); i++) {
                Ajout_vitesse_et_Energie(VitesseMin, VitesseMax,Energie,Matrice_transition, i, max_vitesse, Espace_detat_reduit_appris, max_deadline);
        }
        vector<double> test2;
        for (int i=0; i<Espace_detat_reduit_appris.size(); i++) {
                for (int i2=VitesseMin[i]; i2<=VitesseMax[i];i2++) {
                        //                        test2.push_back(cout_nrj((double)i2,max_vitesse));
                        test2.push_back(0);
                }
                Energie.push_back(test2); test2.clear();
        }
        return 0;
}
// CAlcul et enregistrement des coefficients min de la matrice et de la vitesse choisie à chaque état
int CalculMin_QlearningMatrix(vector<vector<double>> & Energie,vector<vector<double>> & MinEnergie,vector<vector<double>> & vitesse_choisie, vector<int> & VitesseMin) {
        int value;
        vector<double> Ajout, Ajout_vitesse;
        for (int i=0; i<Energie.size(); i++) {
                calculMinEnergie(i,Energie,value);
                Ajout.push_back(Energie[i][value]);
                Ajout_vitesse.push_back(value+VitesseMin[i]);
        }
        MinEnergie.push_back(Ajout);
        vitesse_choisie.push_back(Ajout_vitesse);
        return 0;
}

// Calcul du max avec le smooth maximum => permet de garder la continuité 
int SmoothMinimum_QlearningMatrix(int indice_etat, vector<vector<double>> & Energie, vector<int> & VitesseMin, int vitesse_apprise) {
        //@TODO minimum avec log
        int value=-INFINITY; double sum=0;
        double alpha=10;
        vector<double> Ajout, Ajout_vitesse;
        // A action fixée
        for (int i=0; i<Energie[indice_etat].size(); i++) {
                sum+=exp(-(double)(alpha)*(double)(Energie[indice_etat][i]));
        }
        double resultat = -log(sum);
        for (int i=0; i<Energie[indice_etat].size(); i++) {
                if (Energie[indice_etat][i]==resultat)
                        value=i;
        }
        if (value==-INFINITY)
                cout << "STOP" << endl;
        vitesse_apprise=value;
        // recherche de la valeur resultat dans le vecteur d'Energie
        return 0;
}

int Calcul_Vitesse_gen_apres_Qlearning(bool vitesseMajoritaire,vector<vector<double>> & Energie, vector<int> & VitesseMin, vector<int> & vitesse_gen, vector<vector<double>> & VitesseEnregistrer) {
        for (int i=0; i<Energie.size(); i++) {
                if (Energie[i].size()<=1) {
                        vitesse_gen.push_back((int)VitesseMin[i]);
                } else {
                        if (vitesseMajoritaire) {
                                vitesse_gen.push_back((int)((max_element(VitesseEnregistrer[i].begin(), VitesseEnregistrer[i].end()))-VitesseEnregistrer[i].begin())+VitesseMin[i]);
                        } else {
                                vitesse_gen.push_back((int)(min_element(Energie[i].begin(), Energie[i].end())-Energie[i].begin())+VitesseMin[i]);
                        }
                }
        }
        return 0;
}

// stocke le nombre de passage dans chaque couple (etats,vitesse) possible
int Enregistre_nbre_vitesse(int indice_etat_courant_reduit,int nbbre, vector<vector<double>> & VitesseEnregistrer) {
        nbbre=0;
        for (int jkl=0; jkl<VitesseEnregistrer[indice_etat_courant_reduit].size(); jkl++)
                nbbre+=VitesseEnregistrer[indice_etat_courant_reduit][jkl];
        return 0;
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
                // @TODO cahnger le rand car RAND_MAX est petit par rapport au nombre de simualtion
                //                // CAS Alea de base
                //                nbre_alea = rand()/(double)RAND_MAX;
                // CAS MERSENNE TWISTER
                nbre_alea = dis(generator);
                //                cout << "Random value: " << nbre_alea << endl;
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
                //                cout << " job choisi: " << taille << " " << deadline<< endl;
                somme=0;taille=0;deadline=0;
        }
        sortie_simulation_job.push_back(sortie_taille); sortie_simulation_job.push_back(sortie_deadline);
        return sortie_simulation_job;
}

/*** VERSION OU ON CHOISIT LA VITESSE SELON LE MIN(Q) à CHAQUE PAS ***/
int MinQ_Qlearning(mt19937 & generator,uniform_real_distribution<double> & dis,double gamma,int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double>> & Energie,vector<vector<double>> & Energie_res, int & vitesse_apprise,vector<vector<double>> & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int>> & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<double> > & Matrice_transition, vector<vector<double>> & vitesse_choisie, vector<vector<double>> & MinEnergie,bool afficheEtat496, vector<vector<double>> & etat496) {
        vector<vector<int> > job_arrive; int ct,dt,nbbre;
        
        double NoSmooth = true;
        //@TODO Choisir la vitesse majoritaire sur les 1000 derniers pas à chaque fois, donc à partir de 1000 pas
        cout << "indice " << indice_etat_courant_reduit << " == " << Espace_detat_reduit_appris[indice_etat_courant_reduit] << endl;
        
        if (NoSmooth) {
                calculMinEnergie(indice_etat_courant_reduit, Energie,vitesse_apprise);
        } else {
                int vitesse_apprise_res=vitesse_apprise;
                SmoothMinimum_QlearningMatrix(indice_etat_courant_reduit,Energie, VitesseMin,vitesse_apprise);
                cout << "SmoothEnergie  " << vitesse_apprise << " vs " << vitesse_apprise_res << endl;
                if (vitesse_apprise_res==vitesse_apprise)
                        cout << "STOP" << endl;
        }
        
        cout << "Vitesse APPRISE avant rectification avec OA: " << vitesse_apprise << endl;
        if (vitesse_apprise<=(int)Espace_detat_reduit_appris[indice_etat_courant_reduit][(int)Espace_detat_reduit_appris[indice_etat_courant_reduit].size()-1]/(int)Espace_detat_reduit_appris[indice_etat_courant_reduit].size())
                vitesse_apprise=(int)Espace_detat_reduit_appris[indice_etat_courant_reduit][(int)Espace_detat_reduit_appris[indice_etat_courant_reduit].size()-1]/(int)Espace_detat_reduit_appris[indice_etat_courant_reduit].size();
        
        cout << "Vitesse APPRISE: " << vitesse_apprise << endl;
        
        VitesseEnregistrer[indice_etat_courant_reduit][vitesse_apprise]++;
        
        // Cas ou lon prend la vitesse qui a été le plus visité
        bool VitessseMajoritaire=false;
        //        if (i>40000 && VitessseMajoritaire)
        //                vitesse_apprise = (int)(max_element(VitesseEnregistrer[indice_etat_courant_reduit].begin(), VitesseEnregistrer[indice_etat_courant_reduit].end()) - VitesseEnregistrer[indice_etat_courant_reduit].begin());
        
        vitesse_apprise = VitesseMin[indice_etat_courant_reduit]+vitesse_apprise;
        //        if (i>40000 && VitessseMajoritaire && false)
        //                cout << indice_etat_courant_reduit << " === (" << Espace_detat_reduit_appris[indice_etat_courant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][1]<< "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][2] << ")===> " << vitesse_apprise << "  " << VitesseEnregistrer[indice_etat_courant_reduit] <<  endl;
        
        cout << "indice etat courant (" << Espace_detat_reduit_appris[indice_etat_courant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][1] <<  "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][2] << ") vitesse " << vitesse_apprise << endl;
        job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
        ct=job_arrive[0][0]; dt=job_arrive[1][0]; deadline_res.push_back(dt);taille_res.push_back(ct);
        cout << "JOBS: (" << ct << "," << dt << ")" <<  endl;
        indice_etat_suivant_reduit = Calcul_etat_suivant_espace_general(indice_etat_courant_reduit,dt,ct,vitesse_apprise, Espace_detat_reduit_appris,VitesseMin,VitesseMax,Energie,Matrice_transition, max_deadline, max_vitesse);
        
        Enregistre_nbre_vitesse(indice_etat_courant_reduit,nbbre,VitesseEnregistrer);
        
        alpha = 1/((double)(pow(nbbre+1,(double)2/(double)3)));
        
        if (afficheEtat496)
                etat496.push_back(Energie[496]);
        Energie_res = Energie;
        Q_learning(NoSmooth, i, VitessseMajoritaire,VitesseEnregistrer, Matrice_transition,Energie,alpha,vitesse_apprise,indice_etat_courant_reduit, indice_etat_suivant_reduit, VitesseMin, VitesseMax,max_vitesse,Espace_detat_reduit_appris);
        cout << "Etat prec: " << Espace_detat_reduit_appris[indice_etat_courant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][1] << "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][2]  <<  " -> " << vitesse_apprise << " + " << "(" << ct << "," << dt << ")"  << " -> Etat suiv " << Espace_detat_reduit_appris[indice_etat_suivant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_suivant_reduit][1] << "," << Espace_detat_reduit_appris[indice_etat_suivant_reduit][2] << endl;
        indice_etat_courant_reduit = indice_etat_suivant_reduit;
        
        //        CalculMin_QlearningMatrix(Energie,MinEnergie,vitesse_choisie,VitesseMin); // A décommenter pour les grandes valeurs sinon pas asssez de place mémoire ou alors enregistrer que 1 pas sur 1000
        
        return 0;
}

/*** CAS VITESSES RANDOM \epsilon partie du temps  ***/
int MinQwithepsilon_Qlearning(mt19937 & generator,uniform_real_distribution<double> & dis,double gamma,double epsilon, int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double>> & Energie,vector<vector<double>> & Energie_res, int & vitesse_apprise,vector<vector<double>> & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int>> & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<double> > & Matrice_transition, vector<vector<double>> & vitesse_choisie, vector<vector<double>> & MinEnergie,bool afficheEtat496, vector<vector<double>> & etat496) {
        vector<vector<int> > job_arrive; int ct,dt,nbbre;
        double epsilon_value;
        bool NoSmooth=true;
        
        epsilon_value = rand()/(double)RAND_MAX;
        
        if (epsilon_value<=epsilon) {
                // uniforme dans l'ensemble des actions
                if (VitesseMin[indice_etat_courant_reduit]==VitesseMax[indice_etat_courant_reduit]) {
                        vitesse_apprise = VitesseMin[indice_etat_courant_reduit];
                } else {
                        vitesse_apprise = VitesseMin[indice_etat_courant_reduit]+rand()%(VitesseMax[indice_etat_courant_reduit]-VitesseMin[indice_etat_courant_reduit]);
                }
        } else {
                vitesse_apprise = calculMinEnergie(indice_etat_courant_reduit, Energie,vitesse_apprise);
                vitesse_apprise = VitesseMin[indice_etat_courant_reduit]+vitesse_apprise;
        }
        calculMinEnergie(indice_etat_courant_reduit, Energie,vitesse_apprise);
        vitesse_apprise = VitesseMin[indice_etat_courant_reduit]+vitesse_apprise;
        VitesseEnregistrer[indice_etat_courant_reduit][vitesse_apprise]++;
        
        bool affiche=true;
        job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
        ct=job_arrive[0][0]; dt=job_arrive[1][0]; deadline_res.push_back(dt);taille_res.push_back(ct);
        
        if (affiche)
                cout << "indice etat courant (" << Espace_detat_reduit_appris[indice_etat_courant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][1] <<  "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][2] << ") vitesse " << vitesse_apprise << endl;
        
        indice_etat_suivant_reduit = Calcul_etat_suivant_espace_general(indice_etat_courant_reduit,dt,ct,vitesse_apprise, Espace_detat_reduit_appris,VitesseMin,VitesseMax,Energie,Matrice_transition, max_deadline, max_vitesse);
        
        cout << "indice etat suivant (" << Espace_detat_reduit_appris[indice_etat_suivant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_suivant_reduit][1] <<  "," << Espace_detat_reduit_appris[indice_etat_suivant_reduit][2] << ")" << endl;
        
        alpha = 1/((double)(pow(nbbre+1,(double)2/(double)3)));
        
        Energie_res = Energie;
        bool vitesseMajo = false;
        Q_learning(NoSmooth,i, vitesseMajo, Energie,Matrice_transition,Energie,alpha,vitesse_apprise,indice_etat_courant_reduit, indice_etat_suivant_reduit, VitesseMin, VitesseMax,max_vitesse,Espace_detat_reduit_appris);
        cout << "Etat prec: " << Espace_detat_reduit_appris[indice_etat_courant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][1] << "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][2] <<  " -> " << vitesse_apprise << " + " << "(" << ct << "," << dt << ")"  << " -> Etat suiv " << Espace_detat_reduit_appris[indice_etat_suivant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_suivant_reduit][1] << "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][2] << endl;
        indice_etat_courant_reduit = indice_etat_suivant_reduit;
        return 0;
}


int nbre_job;
/*** CAS VERSION ON UTILISE TOUTES LES VITESSES pour tout i et pour tout a ***/
int MinQ_prti_prta_Qlearning(mt19937 & generator,uniform_real_distribution<double> & dis,double gamma,int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double>> & Energie,vector<vector<double>> & Energie_res, int & vitesse_apprise,vector<vector<double>> & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int>> & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<double> > & Matrice_transition, vector<vector<double>> & vitesse_choisie, vector<vector<double>> & MinEnergie,bool afficheEtat496, vector<vector<double>> & etat496) {
        vector<vector<int> > job_arrive; int ct,dt;
        double nouvelleEnergie;
        bool affiche = false;
        
        // Pour tout etat, etats = indice_etat_courant_reduit && Pour tout action action = vitesse_apprise
        for (int etats=0; etats<Espace_detat_reduit_appris.size(); etats++) {
                
                // Un job différent simulé pour chaque état
                job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
                ct=job_arrive[0][0]; dt=job_arrive[1][0]; deadline_res.push_back(dt);taille_res.push_back(ct);
                
                if (affiche) {
                        cout << "======> ETATS: " << etats << "=(" << Espace_detat_reduit_appris[etats][0] << "," << Espace_detat_reduit_appris[etats][1] << ")" << endl;;//<< Espace_detat_reduit_appris[etats][2] << ")" << endl;
                        cout << "(" << ct << "," << dt << ")" << endl;
                }
                if(ct==4)
                        nbre_job++;
                
                int stop = VitesseMax[etats];//+ct;
                for (int action=VitesseMin[etats]; action<=stop; action++) {
                        
                        indice_etat_suivant_reduit = Calcul_etat_suivant_espace_general(etats,dt,ct,action, Espace_detat_reduit_appris,VitesseMin,VitesseMax,Energie,Matrice_transition, max_deadline, max_vitesse);
                        if (affiche)
                                cout << "next: " << Espace_detat_reduit_appris[indice_etat_suivant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_suivant_reduit][1] << ")" << endl;// ","<< Espace_detat_reduit_appris[indice_etat_suivant_reduit][2] << ")" << endl;
                        alpha = 1/(double)(pow((double)(i+1),(double)2/(double)3));
                        //                        alpha = 1/(double)(i+1);
                        
                        nouvelleEnergie = calculMinEnergie(indice_etat_suivant_reduit, Energie_res,vitesse_apprise); //cout << "vitesse apprise :  " << vitesse_apprise << "  et Energie " << nouvelleEnergie <<  endl;
                        if (affiche)
                                cout << " vitesse " << vitesse_apprise+VitesseMin[indice_etat_suivant_reduit] << endl;
                        Energie[etats][action-VitesseMin[etats]] = (1-alpha)*Energie_res[etats][action-VitesseMin[etats]] + alpha*(cout_nrj_learning((double)action,max_vitesse,VitesseMin[etats])+gamma*nouvelleEnergie);
                }
                if (affiche) {
                        if(etats==33) {
                                cout << "etats problématique" << endl;
                        }
                }
                
        }
        Energie_res = Energie;
        if (affiche) {
                cout << "ENERGIE =========> " << endl;
                Affiche(Energie);
        }
        //        CalculMin_QlearningMatrix(Energie,MinEnergie,vitesse_choisie,VitesseMin); // A décommenter pour les grandes valeurs sinon pas asssez de place mémoire ou alors enregistrer que 1 pas sur 1000
        return 0;
}

/*** CAS VERSION ON UTILISE TOUTES LES VITESSES pour tout i et pour tout a ***/
int MinQ_prta_ievol_Qlearning(double gamma,int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double>> & Energie,vector<vector<double>> & Energie_res, int & vitesse_apprise,vector<vector<double>> & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int>> & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<double> > & Matrice_transition, vector<vector<double>> & vitesse_choisie, vector<vector<double>> & MinEnergie,bool afficheEtat496, vector<vector<double>> & etat496) {
        vector<vector<int> > job_arrive; int ct,dt;//nbbre;
        double nouvelleEnergie;
        
        int action;
        
        // @TODO implémenter les téats les uns après les autres et faire le calcul prta
        calculMinEnergie(indice_etat_courant_reduit, Energie,vitesse_apprise);
        VitesseEnregistrer[indice_etat_courant_reduit][vitesse_apprise]++;
        vitesse_apprise = VitesseMin[indice_etat_courant_reduit]+vitesse_apprise;
        
        job_arrive = simulation_job_generale(matrix_job, max_size, max_deadline,max_period,1);
        ct=job_arrive[0][0]; dt=job_arrive[1][0]; deadline_res.push_back(dt);taille_res.push_back(ct);
        
        
        indice_etat_suivant_reduit = Calcul_etat_suivant_espace_general(indice_etat_courant_reduit,dt,ct,vitesse_apprise, Espace_detat_reduit_appris,VitesseMin,VitesseMax,Energie,Matrice_transition, max_deadline, max_vitesse);
        alpha = 1/(double)(pow((double)(i+1),(double)2/(double)3));
        
        
        nouvelleEnergie=calculMinEnergie(indice_etat_suivant_reduit, Energie,vitesse_apprise);
        Energie[indice_etat_courant_reduit][action-VitesseMin[indice_etat_courant_reduit]] = (1-alpha)*Energie[indice_etat_courant_reduit][action-VitesseMin[indice_etat_courant_reduit]] + alpha*(cout_nrj_learning((double)action,max_vitesse,VitesseMin[indice_etat_courant_reduit])+gamma*nouvelleEnergie);
        
        //cout << "Etat prec: " << Espace_detat_reduit_appris[indice_etat_courant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][1] <<  " -> " << vitesse_apprise << " + " << "(" << ct << "," << dt << ")"  << " -> Etat suiv " << Espace_detat_reduit_appris[indice_etat_suivant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_suivant_reduit][1] << endl;
        indice_etat_courant_reduit = indice_etat_suivant_reduit;
        
        Energie_res = Energie;
        CalculMin_QlearningMatrix(Energie,MinEnergie,vitesse_choisie,VitesseMin);
        return 0;
}

int Calcul_Variance(vector<vector<double> > & Energie, vector<vector<double> > & espace_etat, map<int,vector<Job> > & matrix_job) {
        //@TODO calcul variance pour chaque état 
        vector<int> taille, deadline;
        vector<double> proba;
        for (int i=0; i<espace_etat.size(); i++) {
                cout << "Etat: " << espace_etat[i];
                for (int i=0; i<matrix_job.size(); i++) {// A revoir
                        // détermine l'état suivant
                        taille.push_back(matrix_job[0][i].taille);
                        deadline.push_back(matrix_job[0][i].deadline);
                        proba.push_back((double)(matrix_job[0][i].arrival_rate));
                        
                        //                        int indice_etat_suivant_reduit = Calcul_etat_suivant_espace_general(etats,dt,ct,action, Espace_detat_reduit_appris,VitesseMin,VitesseMax,Energie,Matrice_transition, max_deadline, max_vitesse);
                        //
                }
        }
        
        return 1;
}

//@TODO fonction min_unetat_prta, rajouter l'étude des actions en fonction de l'état considéré
int MinQ_unetat_prta_Qlearning(mt19937 & generator,uniform_real_distribution<double> & dis,double gamma,int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double>> & Energie,vector<vector<double>> & Energie_res, int & vitesse_apprise,vector<vector<double>> & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int>> & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<double> > & Matrice_transition, vector<vector<double>> & vitesse_choisie, vector<vector<double>> & MinEnergie,bool afficheEtat496, vector<vector<double>> & etat496) {
        
        // Simulation tache suivante Jt=(ct,dt)
        vector<vector<int>> job_arrive; int ct,dt;
        job_arrive = simulation_job_generale(matrix_job, max_size, max_deadline,max_period,1);
        ct=job_arrive[0][0]; dt=job_arrive[1][0]; deadline_res.push_back(dt);taille_res.push_back(ct);
        
        // prta \in A(x), compute next state
        //   // Update Q(x,a) prta et x fixé sachant next state
        for (int a=VitesseMin[indice_etat_courant_reduit]; a<=VitesseMax[indice_etat_courant_reduit]; a++) {
                // Calcul etat suivant (x, a, ct, dt)
        }
        
        return 1;
}
int double_Qlearning_Sutton(vector<vector<double>> & Energie2, mt19937 & generator,uniform_real_distribution<double> & dis,double gamma,int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double>> & Energie,vector<vector<double>> & Energie_res, int & vitesse_apprise,vector<vector<double>> & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int>> & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<double> > & Matrice_transition, vector<vector<double>> & vitesse_choisie, vector<vector<double>> & MinEnergie,bool afficheEtat496, vector<vector<double>> & etat496, double epsilon) {
        double epsilon_value; double nouvelleEnergie;
        vector<vector<int>> job_arrive; int ct,dt; int action=0;
        bool affiche=false;
        
        // @TODO avec \epsilon
        vector<vector<double>> Energie_Add = Energie;
        
        // @TODO additionne Energie et Energie1
        Energie_Add=Energie+Energie2;
        //        cout << Energie_Add << endl;
        epsilon_value = rand()/(double)RAND_MAX;
        
        // Choisir A from S utilisant politique de Q
        if (epsilon_value<=epsilon) {
                // uniforme dans l'ensemble des actions
                if (VitesseMin[indice_etat_courant_reduit]==VitesseMax[indice_etat_courant_reduit]) {
                        vitesse_apprise = VitesseMin[indice_etat_courant_reduit];
                } else {
                        vitesse_apprise = VitesseMin[indice_etat_courant_reduit]+rand()%(VitesseMax[indice_etat_courant_reduit]-VitesseMin[indice_etat_courant_reduit]+1);
                }
                if (affiche)
                        cout << "RANDOM " << endl;
        } else {
                calculMinEnergie(indice_etat_courant_reduit, Energie_Add,vitesse_apprise);
                vitesse_apprise = VitesseMin[indice_etat_courant_reduit]+vitesse_apprise;
        }
        if (affiche)
                cout << indice_etat_courant_reduit <<  " cour: " << Espace_detat_reduit_appris[indice_etat_courant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][1] << ") et vitesse_apprise " << vitesse_apprise << endl;// << endl;// ","<< Espace_detat_reduit_appris[indice_etat_suivant_reduit][2] << ")" << endl;
        
        // New tache
        job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
        ct=job_arrive[0][0]; dt=job_arrive[1][0]; deadline_res.push_back(dt);taille_res.push_back(ct);
        if (affiche)
                cout << "===> jobs (" << ct <<"," << dt << ")" << endl;
        // New state = next state
        indice_etat_suivant_reduit = Calcul_etat_suivant_espace_general(indice_etat_courant_reduit,dt,ct,vitesse_apprise, Espace_detat_reduit_appris,VitesseMin,VitesseMax,Energie,Matrice_transition, max_deadline, max_vitesse);
        if (affiche)
                cout << indice_etat_suivant_reduit << " next: " << Espace_detat_reduit_appris[indice_etat_suivant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_suivant_reduit][1] << ")" << endl; // ","<< Espace_detat_reduit_appris[indice_etat_suivant_reduit][2] << ")" << endl;
        
        // Equation
        alpha = 1/(double)(pow((double)(i+1),(double)2/(double)3));
        
        epsilon_value = rand()/(double)RAND_MAX;
        if (epsilon_value>0.5) {
                nouvelleEnergie=calculMinEnergie(indice_etat_suivant_reduit, Energie,action);
                action = VitesseMin[indice_etat_suivant_reduit]+action;
                Energie[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] = (1-alpha)*Energie[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] + alpha*(cout_nrj_learning((double)vitesse_apprise,max_vitesse,VitesseMin[indice_etat_courant_reduit])+gamma*Energie2[indice_etat_suivant_reduit][action-VitesseMin[indice_etat_suivant_reduit]]);
        } else {
                nouvelleEnergie=calculMinEnergie(indice_etat_suivant_reduit, Energie2,action);
                action = VitesseMin[indice_etat_suivant_reduit]+action;
                Energie2[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] = (1-alpha)*Energie2[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] + alpha*(cout_nrj_learning((double)vitesse_apprise,max_vitesse,VitesseMin[indice_etat_courant_reduit])+gamma*Energie[indice_etat_suivant_reduit][action-VitesseMin[indice_etat_suivant_reduit]]);
        }
        // Next state
        indice_etat_courant_reduit=indice_etat_suivant_reduit;
        
        return 1;
}

int Speedy_Qlearning_Azar(vector<vector<double>> & Energie2, mt19937 & generator,uniform_real_distribution<double> & dis,double gamma,int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double>> & Energie_k,vector<vector<double>> & Energie_kp1,vector<vector<double>> & Energie_km1, int & vitesse_apprise,vector<vector<double>> & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int>> & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<double> > & Matrice_transition, vector<vector<double>> & vitesse_choisie, vector<vector<double>> & MinEnergie,bool afficheEtat496, vector<vector<double>> & etat496, double epsilon) {
        //        double epsilon_value;
        double nouvelleEnergie, ancienneEnergie, Ak, Akm1;
        
        vector<vector<int>> job_arrive; int ct,dt;
        //        int action=0;
        //        bool affiche=false;
        
        alpha = 1/(double)(pow((double)(i+1),(double)2/(double)3));
        //        alpha = 1/(double)(i+1);
        
        for (int etats=0; etats<Espace_detat_reduit_appris.size(); etats++) {
                int stop = VitesseMax[etats];
                for (int action=VitesseMin[etats]; action<=stop; action++) {
                        job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
                        ct=job_arrive[0][0]; dt=job_arrive[1][0]; deadline_res.push_back(dt);taille_res.push_back(ct);
                        
                        // On a Energie (= Qk et Qk+1 actualisé), Energie_res (= Qk-1)
                        indice_etat_suivant_reduit = Calcul_etat_suivant_espace_general(etats,dt,ct,action, Espace_detat_reduit_appris,VitesseMin,VitesseMax,Energie_k,Matrice_transition, max_deadline, max_vitesse);
                        
                        ancienneEnergie = calculMinEnergie(indice_etat_suivant_reduit, Energie_km1, vitesse_apprise);
                        nouvelleEnergie = calculMinEnergie(indice_etat_suivant_reduit, Energie_k, vitesse_apprise);
                        
                        Akm1 = cout_nrj_learning((double)action,max_vitesse,VitesseMin[etats])+gamma*ancienneEnergie;
                        Ak   = cout_nrj_learning((double)action,max_vitesse,VitesseMin[etats])+gamma*nouvelleEnergie;
                        
                        Energie_kp1[etats][action-VitesseMin[etats]] = (1-alpha)*Energie_k[etats][action-VitesseMin[etats]] + (1-alpha)*Ak + (2*alpha-1)*Akm1;
                }
                
        }
        
        Energie_k=Energie_kp1;
        Energie_km1=Energie_k;
        
        return 1;
}

int Speedy_Qlearning_Par_Construction(vector<vector<double>> & Energie2, mt19937 & generator,uniform_real_distribution<double> & dis,double gamma,int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double>> & Energie_k,vector<vector<double>> & Energie_kp1,vector<vector<double>> & Energie_km1, int & vitesse_apprise,vector<vector<double>> & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int & i, vector<vector<int>> & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<int> > & nbre_passage, vector<vector<double>> & vitesse_choisie, vector<vector<double>> & MinEnergie,bool afficheEtat496, vector<vector<double>> & etat496) {
        
        double nouvelleEnergie, ancienneEnergie, Ak, Akm1;
        vector<vector<int>> job_arrive; int ct,dt;
        //        bool affiche=false;
        vector<vector<int>> espace_reserve=Espace_detat_reduit_appris;
        int grandeur = (int)(espace_reserve.size())-1;
        
        alpha = 1/(double)(pow((double)(i+1),(double)2/(double)3));
        //        alpha = 1/(double)(i+1);
        
        for (int etats=0; etats<espace_reserve.size(); etats++) {
                int stop = VitesseMax[etats];
                for (int action=VitesseMin[etats]; action<=stop; action++) {
                        job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
                        ct=job_arrive[0][0]; dt=job_arrive[1][0]; deadline_res.push_back(dt);taille_res.push_back(ct);
                        
                        // On a Energie (= Qk et Qk+1 actualisé), Energie_res (= Qk-1)
                        indice_etat_suivant_reduit = Calcul_etat_suivant_espace_general_BIS(etats,dt,ct,action, Espace_detat_reduit_appris,VitesseMin,VitesseMax,Energie_k,nbre_passage, max_deadline, max_vitesse, MinEnergie, VitesseEnregistrer);
                        
                        if (grandeur<indice_etat_suivant_reduit) {
                                Energie_km1=Energie_k;
                                Energie_kp1=Energie_k;
                        }
                        
                        ancienneEnergie = calculMinEnergie(indice_etat_suivant_reduit, Energie_km1, vitesse_apprise);
                        nouvelleEnergie = calculMinEnergie(indice_etat_suivant_reduit, Energie_k, vitesse_apprise);
                        
                        Akm1 = cout_nrj_learning((double)action,max_vitesse,VitesseMin[etats])+gamma*ancienneEnergie;
                        Ak   = cout_nrj_learning((double)action,max_vitesse,VitesseMin[etats])+gamma*nouvelleEnergie;
                        
                        // CAS SQL Devraj & Meyn
                        //                        Energie_kp1[etats][action-VitesseMin[etats]] = (1-alpha)*Energie_k[etats][action-VitesseMin[etats]] + (1-alpha)*Ak + (2*alpha-1)*Akm1;
                        
                        // CAS plus aggressive
                        Energie_kp1[etats][action-VitesseMin[etats]] = (1-alpha)*Energie_k[etats][action-VitesseMin[etats]] + alpha*Akm1 + Ak - Akm1;
                        
                }
        }
        Energie_k=Energie_kp1;
        Energie_km1=Energie_k;
        
        return 0;
}

int SARSA_Sutton(mt19937 & generator,uniform_real_distribution<double> & dis,double gamma,int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double>> & Energie,vector<vector<double>> & Energie_res, int & vitesse_apprise,vector<vector<double>> & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int>> & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<double> > & Matrice_transition, vector<vector<double>> & vitesse_choisie, vector<vector<double>> & MinEnergie,bool afficheEtat496, vector<vector<double>> & etat496, double epsilon) {
        // @TODO avec \epsilon
        double epsilon_value;
        vector<vector<int>> job_arrive; int ct,dt;
        bool affiche = false;
        int vitesse_apprise_suiv=0;
        
        if (affiche)
                cout << "deb: " << vitesse_apprise << "  " << Espace_detat_reduit_appris[indice_etat_courant_reduit] << endl;
        
        if (affiche)
                cout << indice_etat_courant_reduit <<  " cour: " << Espace_detat_reduit_appris[indice_etat_courant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][1] << ") et vitesse_apprise " << vitesse_apprise << endl;// << endl;// ","<< Espace_detat_reduit_appris[indice_etat_suivant_reduit][2] << ")" << endl;
        // New tache
        job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
        ct=job_arrive[0][0]; dt=job_arrive[1][0]; deadline_res.push_back(dt);taille_res.push_back(ct);
        
        if (affiche)
                cout << "===> jobs (" << ct <<"," << dt << ")" << endl;
        // New state = next state
        indice_etat_suivant_reduit = Calcul_etat_suivant_espace_general(indice_etat_courant_reduit,dt,ct,vitesse_apprise, Espace_detat_reduit_appris,VitesseMin,VitesseMax,Energie,Matrice_transition, max_deadline, max_vitesse);
        if (affiche)
                cout << indice_etat_suivant_reduit << " next: " << Espace_detat_reduit_appris[indice_etat_suivant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_suivant_reduit][1] << ")" << endl; // ","<< Espace_detat_reduit_appris[indice_etat_suivant_reduit][2] << ")" << endl;
        
        epsilon_value = rand()/(double)RAND_MAX;
        // Choisir A' from S' utilisant politique de Q
        if (epsilon_value<=epsilon) {
                // uniforme dans l'ensemble des actions
                if (VitesseMin[indice_etat_suivant_reduit]==VitesseMax[indice_etat_suivant_reduit]) {
                        vitesse_apprise_suiv = VitesseMin[indice_etat_suivant_reduit];
                } else {
                        vitesse_apprise_suiv = VitesseMin[indice_etat_suivant_reduit]+(int)rand()%(VitesseMax[indice_etat_suivant_reduit]-VitesseMin[indice_etat_suivant_reduit]+1);
                }
                if (affiche)
                        cout << "RANDOM " << epsilon << endl;
        } else {
                calculMinEnergie(indice_etat_suivant_reduit, Energie,vitesse_apprise_suiv);
                vitesse_apprise_suiv = VitesseMin[indice_etat_suivant_reduit]+vitesse_apprise_suiv;
        }
        
        if (affiche)
                cout << "vitesse apprise etat next: " << vitesse_apprise_suiv << endl;
        
        // Equation
        alpha = 1/(double)(pow((double)(i+1),(double)2/(double)3));
        //        if (indice_etat_suivant_reduit)
        //                cout <<Energie[indice_etat_suivant_reduit][vitesse_apprise_suiv-VitesseMin[indice_etat_suivant_reduit]] << endl;
        cout << indice_etat_courant_reduit << "  " << indice_etat_suivant_reduit << endl;
        cout << alpha << "  " << Energie[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] << "  " << Energie[indice_etat_suivant_reduit][vitesse_apprise_suiv-VitesseMin[indice_etat_suivant_reduit]] << "  " << cout_nrj_learning((double)vitesse_apprise,max_vitesse,VitesseMin[indice_etat_courant_reduit]) << endl;
        
        Energie[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] = (1-alpha)*Energie[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] + alpha*(cout_nrj_learning((double)vitesse_apprise,max_vitesse,VitesseMin[indice_etat_courant_reduit])+gamma*Energie[indice_etat_suivant_reduit][vitesse_apprise_suiv-VitesseMin[indice_etat_suivant_reduit]]);
        
        indice_etat_courant_reduit=indice_etat_suivant_reduit;
        vitesse_apprise=vitesse_apprise_suiv;
        
        return 1;
}

//int nbre_etat0,nbre_etat1,nbre_etat2,nbre_etat9,nbre_etat10,nbre_etat11;
int Qlearning_Sutton(mt19937 & generator,uniform_real_distribution<double> & dis,double gamma,int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double>> & Energie,vector<vector<double>> & Energie_res, int & vitesse_apprise,vector<vector<double>> & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int>> & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<double> > & Matrice_transition, vector<vector<double>> & vitesse_choisie, vector<vector<double>> & MinEnergie,bool afficheEtat496, vector<vector<double>> & etat496, double epsilon) {
        // @TODO avec \epsilon
        double epsilon_value; double nouvelleEnergie;
        vector<vector<int>> job_arrive; int ct,dt; int action=0;
        bool affiche = false;
        
        epsilon_value = rand()/(double)RAND_MAX;
        
        // Choisir A from S utilisant politique de Q
        if (epsilon_value<=epsilon) {
                // uniforme dans l'ensemble des actions
                if (VitesseMin[indice_etat_courant_reduit]==VitesseMax[indice_etat_courant_reduit]) {
                        vitesse_apprise = VitesseMin[indice_etat_courant_reduit];
                } else {
                        vitesse_apprise = VitesseMin[indice_etat_courant_reduit]+(int)rand()%(VitesseMax[indice_etat_courant_reduit]-VitesseMin[indice_etat_courant_reduit]+1);
                }
                if (affiche)
                        cout << "RANDOM " << epsilon_value << endl;
        } else {
                calculMinEnergie(indice_etat_courant_reduit, Energie,vitesse_apprise);
                vitesse_apprise = VitesseMin[indice_etat_courant_reduit]+vitesse_apprise;
        }
        if (affiche)
                cout << indice_etat_courant_reduit <<  " cour: " << Espace_detat_reduit_appris[indice_etat_courant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][1] << ") et vitesse_apprise " << vitesse_apprise << endl;// << endl;// ","<< Espace_detat_reduit_appris[indice_etat_suivant_reduit][2] << ")" << endl;
        
        // New tache
        job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
        ct=job_arrive[0][0]; dt=job_arrive[1][0]; deadline_res.push_back(dt);taille_res.push_back(ct);
        if (affiche)
                cout << "===> jobs (" << ct <<"," << dt << ")" << endl;
        // New state = next state
        indice_etat_suivant_reduit = Calcul_etat_suivant_espace_general(indice_etat_courant_reduit,dt,ct,vitesse_apprise, Espace_detat_reduit_appris,VitesseMin,VitesseMax,Energie,Matrice_transition, max_deadline, max_vitesse);
        if (affiche)
                cout << indice_etat_suivant_reduit << " next: " << Espace_detat_reduit_appris[indice_etat_suivant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_suivant_reduit][1] << ")" << endl; // ","<< Espace_detat_reduit_appris[indice_etat_suivant_reduit][2] << ")" << endl;
        
        //        // Equation (i==9 || i==10 || i==11 || i==0 || i==1 || i==2 )
        //        if (indice_etat_courant_reduit==0) {
        //                nbre_etat0++;
        //                alpha = 1/(double)(pow((double)(nbre_etat0+1),(double)2/(double)3));
        //        } else if (indice_etat_courant_reduit==1) {
        //                nbre_etat1++;
        //                alpha = 1/(double)(pow((double)(nbre_etat1+1),(double)2/(double)3));
        //        } else if (indice_etat_courant_reduit==2) {
        //                nbre_etat2++;
        //                alpha = 1/(double)(pow((double)(nbre_etat2+1),(double)2/(double)3));
        //        } else if (indice_etat_courant_reduit==9) {
        //                nbre_etat9++;
        //                alpha = 1/(double)(pow((double)(nbre_etat9+1),(double)2/(double)3));
        //        } else if (indice_etat_courant_reduit==10) {
        //                nbre_etat10++;
        //                alpha = 1/(double)(pow((double)(nbre_etat10+1),(double)2/(double)3));
        //        } else if (indice_etat_courant_reduit==11) {
        //                nbre_etat11++;
        //                alpha = 1/(double)(pow((double)(nbre_etat11+1),(double)2/(double)3));
        //        }
        alpha = 1/(double)(pow((double)(i+1),(double)2/(double)3));
        //        alpha =0.3;
        nouvelleEnergie=calculMinEnergie(indice_etat_suivant_reduit, Energie,action);
        
        Energie[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] = (1-alpha)*Energie[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] + alpha*(cout_nrj_learning((double)vitesse_apprise,max_vitesse,VitesseMin[indice_etat_courant_reduit])+gamma*nouvelleEnergie);
        
        // Next state
        indice_etat_courant_reduit=indice_etat_suivant_reduit;
        if (affiche)
                cout << "energie " << Energie[9] << endl;
        return 1;
}

int Qlearning_Sutton_Par_Construction(mt19937 & generator,uniform_real_distribution<double> & dis,double gamma,int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit, vector<int> & etatprecOA, vector<int> & etatsuivOA,vector<vector<double>> & Energie,vector<vector<double>> & Energie_res, int & vitesse_apprise,vector<vector<double>> & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int>> & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<int> > & nbre_passage, vector<int> & vitesse_choisie_BIS, vector<vector<double>> & MinEnergie,bool afficheEtat496, vector<vector<double>> & etat496, double epsilon, double & sommeLearningEnergie, double & energie_OA_tot, double & energie_Qlearning_tot) {
        // @TODO avec \epsilon
        double epsilon_value; double nouvelleEnergie;
        vector<vector<int>> job_arrive; int ct,dt; int action=0;
        bool affiche = false;
        
        if (affiche)
                cout << "Energie: " << Energie[indice_etat_courant_reduit];
        
        int vitesse_apprise_OA;
        
        epsilon = 0.2;
        epsilon_value = rand()/(double)RAND_MAX;
        
        // Choisir A from S utilisant politique de Q
        if (epsilon_value<=epsilon) {
                // uniforme dans l'ensemble des actions
                
                //                if (VitesseMin[indice_etat_courant_reduit]==VitesseMax[indice_etat_courant_reduit]) {
                //                        vitesse_apprise = VitesseMin[indice_etat_courant_reduit];
                //                } else {
                //                        vitesse_apprise = VitesseMin[indice_etat_courant_reduit]+(int)rand()%(VitesseMax[indice_etat_courant_reduit]-VitesseMin[indice_etat_courant_reduit]+1);
                //                }
                double test = (float)rand()/(float)RAND_MAX;
                if (affiche)
                        cout << "test: " << test << endl;
                if (VitesseMin[indice_etat_courant_reduit]!=VitesseMax[indice_etat_courant_reduit]) {
                        if (test >0.5) {
                                vitesse_apprise = VitesseMin[indice_etat_courant_reduit];
                        } else {
                                vitesse_apprise = VitesseMin[indice_etat_courant_reduit]+1;
                        }
                } else {
                        vitesse_apprise = VitesseMin[indice_etat_courant_reduit];
                }
        } else {
                calculMinEnergie(indice_etat_courant_reduit, Energie,vitesse_apprise);
                vitesse_apprise = VitesseMin[indice_etat_courant_reduit]+vitesse_apprise;
        }
        
        energie_Qlearning_tot += pow(gamma,i) * cout_nrj_learning(vitesse_apprise, max_vitesse,0);
        if (affiche)
                cout << "Affichage Energie Qlearning total: " << energie_Qlearning_tot << endl;
        
        //        if (vitesse_apprise<=(int)Espace_detat_reduit_appris[indice_etat_courant_reduit][(int)Espace_detat_reduit_appris[indice_etat_courant_reduit].size()-1]/(int)Espace_detat_reduit_appris[indice_etat_courant_reduit].size()) {
        //                vector<double> test;
        //                for (int i=0; i<Espace_detat_reduit_appris[indice_etat_courant_reduit].size(); i++) {
        //                        test.push_back((double)Espace_detat_reduit_appris[indice_etat_courant_reduit][i]);
        //                }
        //                vitesse_apprise = (int) calcul_vitesse_OA(test);
        //        }
        
        //        cout << "Vitesse APPRISE: " << vitesse_apprise << endl;
        //        if (i>90000) {
        //                Affiche(Espace_detat_reduit_appris[indice_etat_courant_reduit]);
        //                cout << " suite " << endl;
        //        }
        //        if (i>90000 && Espace_detat_reduit_appris[indice_etat_courant_reduit][0]==0 && Espace_detat_reduit_appris[indice_etat_courant_reduit][1]==1 && Espace_detat_reduit_appris[indice_etat_courant_reduit][2]==5) {
        //                cout << "stop: " << Energie[indice_etat_courant_reduit] << endl;
        //                cout << "nbrePassage: " << nbre_passage[indice_etat_courant_reduit] << endl;
        //        }
        
        if (affiche)
                cout << indice_etat_courant_reduit <<  " Etat_courant: (" << Espace_detat_reduit_appris[indice_etat_courant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][1] << ","<< Espace_detat_reduit_appris[indice_etat_suivant_reduit][2] << ") et vitesse_apprise " << vitesse_apprise << endl;
        
        // New tache
        job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
        ct=job_arrive[0][0]; dt=job_arrive[1][0]; deadline_res.push_back(dt);taille_res.push_back(ct);
        // Next state
        indice_etat_suivant_reduit = Calcul_etat_suivant_espace_general_BIS(indice_etat_courant_reduit,dt,ct,vitesse_apprise, Espace_detat_reduit_appris,VitesseMin,VitesseMax,Energie,nbre_passage, max_deadline, max_vitesse, MinEnergie, VitesseEnregistrer);
        if (affiche) {
                cout << "===> New_Jobs (" << ct <<"," << dt << ")" << endl;
                //                cout << "Min " << VitesseMin << " Max " << VitesseMax << " Energie " << Energie << " espace_detat " << Espace_detat_reduit_appris << endl;
                cout << "index: " << indice_etat_suivant_reduit << " etat_suivant: (" << Espace_detat_reduit_appris[indice_etat_suivant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_suivant_reduit][1] << "," << Espace_detat_reduit_appris[indice_etat_suivant_reduit][2]  << ")" << endl;
                //                cout << "etat suivant " << Espace_detat_reduit_appris[indice_etat_suivant_reduit];
        }
        
        nbre_passage[indice_etat_suivant_reduit][0]++;
        alpha = 1/(double)(pow((double)(nbre_passage[indice_etat_courant_reduit][0]),(double)2/(double)3));
        
        nouvelleEnergie = calculMinEnergie(indice_etat_suivant_reduit, Energie,action);
        
        //        if (false && i>90000 && Espace_detat_reduit_appris[indice_etat_courant_reduit][0]==0 && Espace_detat_reduit_appris[indice_etat_courant_reduit][1]==1 && Espace_detat_reduit_appris[indice_etat_courant_reduit][2]==5) {
        //                cout << Energie[indice_etat_courant_reduit] << endl;
        //        }
        
        sommeLearningEnergie += pow(gamma,nbre_passage[indice_etat_courant_reduit][0]) * cout_nrj_learning((double)vitesse_apprise,max_vitesse,0);
        
        Energie[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] = (1-alpha)*Energie[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] + alpha*(cout_nrj_learning((double)vitesse_apprise,max_vitesse,VitesseMin[indice_etat_courant_reduit])+gamma*nouvelleEnergie);
        if (affiche)
                cout << "EnergieApres: " << Energie[indice_etat_courant_reduit];
        
        //        if (false)
        //                cout << "ComputedEnergie: " << Energie[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] << " et alpha: " << alpha << endl;
        
        if (indice_etat_courant_reduit<(int)vitesse_choisie_BIS.size()-1) {
                vitesse_choisie_BIS[indice_etat_courant_reduit]=vitesse_apprise;
        } else {
                vitesse_choisie_BIS.push_back(vitesse_apprise);
        }
        
        vitesse_apprise_OA = calcul_vitesse_OA(etatprecOA);
        Calcul_etat_suivant_espace_general_BISOA(etatprecOA,etatsuivOA,dt,ct,vitesse_apprise_OA,Espace_detat_reduit_appris);
        energie_OA_tot += pow(gamma,i) * cout_nrj_learning(vitesse_apprise_OA, max_vitesse,0);
        if (affiche)
                cout << "Affichage Energie OA total: " << energie_OA_tot << endl;
        
        //        if (false && affiche && energie_OA_tot!=energie_Qlearning_tot) {
        //                cout << energie_OA_tot << "  " << energie_Qlearning_tot << endl;
        //                cout << energie_OA_tot - energie_Qlearning_tot << endl;
        //        }
        
        // Next state
        indice_etat_courant_reduit=indice_etat_suivant_reduit;
        etatprecOA=etatsuivOA;
        
        return 1;
}


int Qlearning_lambda_Sutton_Par_Construction(mt19937 & generator,uniform_real_distribution<double> & dis,double gamma,int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double>> & Energie,vector<vector<double>> & Trace, int & vitesse_apprise,vector<vector<double>> & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int>> & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<int> > & nbre_passage, vector<vector<double> > & vitesse_choisie, vector<vector<double>> & MinEnergie,bool afficheEtat496, vector<vector<double>> & etat496, double epsilon) {
        double epsilon_value;
        //        double nouvelleEnergie;
        vector<vector<int>> job_arrive; int ct,dt;
        //        int action=0;
        bool affiche = false; int vitesse_apprise_suiv=0, vitesse_apprise_suiv_optimal=0;
        double delta=0;
        
        //        vector<vector<double>> Trace;     // déclaré dans la fonction d'apprentissage
        double lambda=0.4;                // trace decay parameter to fix
        
        // New tache
        job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
        ct=job_arrive[0][0]; dt=job_arrive[1][0]; deadline_res.push_back(dt);taille_res.push_back(ct);
        
        int longueur=(int)Espace_detat_reduit_appris.size();
        // Etat_suivant
        indice_etat_suivant_reduit = Calcul_etat_suivant_espace_general_BIS(indice_etat_courant_reduit,dt,ct,vitesse_apprise, Espace_detat_reduit_appris,VitesseMin,VitesseMax,Energie,nbre_passage, max_deadline, max_vitesse, MinEnergie, VitesseEnregistrer);
        
        if (affiche)
                cout << "test ==>  "  <<  longueur << "  " << Espace_detat_reduit_appris.size() << endl;
        if(longueur<Espace_detat_reduit_appris.size()) {
                Trace=Energie;
        }
        if (affiche)
                cout << "index: " << indice_etat_courant_reduit << " next: " << Espace_detat_reduit_appris[indice_etat_courant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_courant_reduit][1] << ") vitesse apprise " << vitesse_apprise <<  endl; // ","<< Espace_detat_reduit_appris[indice_etat_suivant_reduit][2] << ")" << endl;
        
        // vitesse apprise espilon greedy
        epsilon_value = rand()/(double)RAND_MAX;
        // Choisir A' from S' utilisant politique de Q
        if (epsilon_value<=epsilon) {
                // uniforme dans l'ensemble des actions
                if (VitesseMin[indice_etat_suivant_reduit]==VitesseMax[indice_etat_suivant_reduit]) {
                        vitesse_apprise_suiv = VitesseMin[indice_etat_suivant_reduit];
                } else {
                        vitesse_apprise_suiv = VitesseMin[indice_etat_suivant_reduit]+(int)rand()%(VitesseMax[indice_etat_suivant_reduit]-VitesseMin[indice_etat_suivant_reduit]+1);
                }
                if (affiche)
                        cout << "RAND " << endl;
        } else {
                calculMinEnergie(indice_etat_suivant_reduit, Energie,vitesse_apprise_suiv);
                vitesse_apprise_suiv = VitesseMin[indice_etat_suivant_reduit]+vitesse_apprise_suiv;
        }
        if (affiche)
                cout << "index: " << indice_etat_suivant_reduit << " next: " << Espace_detat_reduit_appris[indice_etat_suivant_reduit][0] << "," << Espace_detat_reduit_appris[indice_etat_suivant_reduit][1] << ") vitesse apprise optimal " << vitesse_apprise_suiv <<  endl; // ","<< Espace_detat_reduit_appris[indice_etat_suivant_reduit][2] << ")" << endl;
        
        // vitesse optimal
        calculMinEnergie(indice_etat_suivant_reduit, Energie,vitesse_apprise_suiv_optimal);
        vitesse_apprise_suiv_optimal = VitesseMin[indice_etat_suivant_reduit]+vitesse_apprise_suiv_optimal;
        if (affiche)
                cout << "optimal " << vitesse_apprise_suiv_optimal << endl;
        
        // calcul de delta
        delta=cout_nrj_learning((double)vitesse_apprise,max_vitesse,VitesseMin[indice_etat_courant_reduit])+gamma*Energie[indice_etat_suivant_reduit][vitesse_apprise_suiv_optimal-VitesseMin[indice_etat_suivant_reduit]]-Energie[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]];
        
        // modif de la trace => cas accumulating traces
        Trace[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]]+=1;
        if (affiche)
                cout << "====> delta et Trace " << delta << "  " << Trace[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] << endl;
        
        if (vitesse_apprise_suiv!=vitesse_apprise_suiv_optimal) {
                if (affiche)
                        cout << "FIN DE TRACE" << endl;
        }
        // Actualisation pour tous les états
        for (int etats=0; etats<Espace_detat_reduit_appris.size(); etats++) {
                for (int action=VitesseMin[etats]; action<=VitesseMax[etats]; action++) {
                        Energie[etats][action-VitesseMin[etats]]+=alpha*delta*Trace[etats][action-VitesseMin[etats]];
                        if (vitesse_apprise_suiv==vitesse_apprise_suiv_optimal) {
                                Trace[etats][action-VitesseMin[etats]]=gamma*lambda*Trace[etats][action-VitesseMin[etats]];
                        } else {
                                Trace[etats][action-VitesseMin[etats]]=0;
                        }
                }
        }
        if (affiche)
                cout << Trace << endl;
        if (affiche)
                cout << Energie << endl;
        
        indice_etat_courant_reduit=indice_etat_suivant_reduit;
        vitesse_apprise=vitesse_apprise_suiv;
        
        if (affiche)
                cout << "sortie " << indice_etat_suivant_reduit << "  " << vitesse_apprise_suiv <<  endl;
        return 1;
}

// TODO ZAP_Qlearning
int ZAP_Qlearning(mt19937 & generator,uniform_real_distribution<double> & dis,double gamma,int & indice_etat_courant_reduit,int & indice_etat_suivant_reduit,vector<vector<double>> & Energie,vector<vector<double>> & Energie_res, int & vitesse_apprise,vector<vector<double>> & VitesseEnregistrer, vector<int> & VitesseMin, vector<int> & VitesseMax,int i, vector<vector<int>> & Espace_detat_reduit_appris, vector<double> & deadline_res, vector<double> & taille_res, map<int,vector<Job> > & matrix_job, int max_size, int max_deadline,int max_period, double & alpha, int max_vitesse,vector<vector<double> > & Matrice_transition, vector<vector<double>> & vitesse_choisie, vector<vector<double>> & MinEnergie,bool afficheEtat496, vector<vector<double>> & etat496, double epsilon)  {
        //        double nouvelleEnergie;
        //        vector<vector<int>> job_arrive; int ct,dt; int action;
        //        
        //        vector<vector<double>> Mat,chapMat, chapMatpseudoInv; // A definir en général dans la fonction d'apprentissage
        //        double beta  = 1/(double)i;
        //        alpha = 1/(double)i;
        //        
        //        // New tache
        //        job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
        //        ct=job_arrive[0][0]; dt=job_arrive[1][0]; deadline_res.push_back(dt);taille_res.push_back(ct);
        //        
        //        // Calcul du max de letat en cours
        //        nouvelleEnergie = calculMinEnergie(indice_etat_suivant_reduit, Energie,action);
        //        
        //        // Actualisation de Mat
        //        Mat=Mat+beta*(Mat-chapMat);
        //        
        //        // passer d'un vecteur<vecteur<double>> à Eigen::MatrixXd
        //        
        //        // pseudo inverse de MAt chapMatpseudoInv
        //        Eigen::MatrixXd Mat_Eigen;
        //        
        //        // En deux étapes: 1) Orthogonalisation puis 2) PseudoInverse
        //        
        //        Eigen::MatrixXd pinv = Mat_Eigen.completeOrthogonalDecomposition().pseudoInverse();
        //        
        //        // Actualisation de Q
        //        //        Energie=Energie - alpha*(cout_nrj_learning((double)vitesse_apprise,max_vitesse,VitesseMin[indice_etat_courant_reduit])+gamma*nouvelleEnergie - Energie[indice_etat_courant_reduit][vitesse_apprise])*chapMatpseudoInv;
        //        
        return 0;
}


//@DONE comparaison VI et Qlearning pour établir la convergence
bool comparaison(vector<vector<double>> & Energie, vector<vector<vector<double >>> & sortie_VI, vector<int> & VitesseMin) {
        vector<double> diff; bool sortie=true;
        //cout << "===> " << endl;
        int value; vector<vector<double>> MinEnergie;
        vector<double> Ajout, Ajout_vitesse;
        for (int i=0; i<Energie.size(); i++) {
                calculMinEnergie(i,Energie,value);
                Ajout.push_back(Energie[i][value]);
                Ajout_vitesse.push_back(value+VitesseMin[i]);
        }
        MinEnergie.push_back(Ajout);
        
        for (int i=0; i<sortie_VI[0][0].size();i++) {
                //cout <<abs(sortie_VI[0][0][i]-MinEnergie[0][i]) << endl;
                //                (i==9 || i==10 || i==11 || i==0 || i==1 || i==2 )
                //                | i==749 || i==532 || i==791 || i==815|| i==538 || i==521)
                //                && (i==0 || i==1 || i==2 || i==46)
                if (abs(sortie_VI[0][0][i]-MinEnergie[0][i])>0.1 ) {
                        sortie=false; break;
                }
        }
        return sortie;
}

bool comparaison_BIS(vector<vector<double>> & Energie, vector<vector<vector<double >>> & sortie_VI, vector<int> & VitesseMin, vector<vector<int>> & Espace_detat_reduit_appris, vector<vector<int>> & Espace_detat_reduit_appris_BIS) {
        vector<double> diff; bool sortie=true;
        
        int value; vector<vector<double>> MinEnergie;
        vector<double> Ajout, Ajout_vitesse;
        for (int i=0; i<Energie.size(); i++) {
                calculMinEnergie(i,Energie,value);
                Ajout.push_back(Energie[i][value]);
                Ajout_vitesse.push_back(value+VitesseMin[i]);
        }
        MinEnergie.push_back(Ajout);
        
        vector<int> position_espace_VI;
        for (int i=0;i<Espace_detat_reduit_appris_BIS.size();i++) {
                for (int j=0; j<Espace_detat_reduit_appris.size(); j++) {
                        if (Espace_detat_reduit_appris_BIS[i]==Espace_detat_reduit_appris[j]) {
                                position_espace_VI.push_back(j);
                                break;
                        }
                }
        }
        
        for (int i=0; i<position_espace_VI.size();i++) {
                //                cout <<sortie_VI[0][0][position_espace_VI[i]] << "  " << MinEnergie[0][i] << endl;
                if (abs(sortie_VI[0][0][position_espace_VI[i]]-MinEnergie[0][i])>0.1) {
                        sortie=false; break;
                }
        }
        return sortie;
}

int Online_Model_Based_Learning(mt19937 generator,uniform_real_distribution<double> dis, double gamma,int max_deadline, int max_size, int max_period,  map<int,vector<Job> > & matrix_job, vector<vector<int> > & Espace_detat_reduit_appris, vector<vector<double> > & Matrice_transition, int max_vitesse, vector<int> & vitesse_gen, int nb_simulation_apprentissage, vector<int> & Etatvisiter, vector<vector<vector<double > > > & sortie_VI) {
        
        // Initialisation des parametres du Qlearning
        double learning_rate=0.9, discount_factor=gamma;
        vector<vector<double> > MinEnergie;
        vector<vector<double> > VitesseEnregistrer;
        
        // @TODO boucle sur le nombre diteration et sur la convergence ?
        // @TODO construction de l'espace detat au fur et à mesure
        Espace_detat_reduit_appris.erase(Espace_detat_reduit_appris.begin()+1, Espace_detat_reduit_appris.end());
        
        vector<vector<int> > job_arrive,nbre_passage; vector<int> add; add.push_back(0);
        nbre_passage.push_back(add);
        vector<int> deadline_res,taille_res,VitesseMin,VitesseMax;
        vector<vector<double> > Energie;
        int ct,dt,indice_etat_suivant_reduit,indice_etat_courant_reduit = 0,vitesse_apprise = 0;
        int nbre_pas_apprentissage = 10000;
        double nouvelleEnergie;
        double value; int position,vitesse_OA,vitesse_OAplus;
        vector<double> EnergieStock; double energieProvOA,energieProvOAplus;
        
        vector<vector<int> > Matrice_transition_generale; // (statePrev, speed, stateSuiv)
        vector<double> Associated_State_counter; // nbre de
        vector<double> Test; Test.push_back(indice_etat_courant_reduit); Test.push_back(vitesse_apprise); Test.push_back(indice_etat_suivant_reduit); Test.push_back(1);
        
        for (int i=0; i<nbre_pas_apprentissage;i++) {
                
                // Création d'un job
                job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
                ct=job_arrive[0][0]; dt=job_arrive[1][0]; deadline_res.push_back(dt);taille_res.push_back(ct);
                cout << "(" << ct << "," << dt << ")" << endl;
                
                // Calcul etat suivant
                indice_etat_suivant_reduit = Calcul_etat_suivant_espace_general_BIS(indice_etat_courant_reduit,dt,ct,vitesse_apprise, Espace_detat_reduit_appris,VitesseMin,VitesseMax,Energie,nbre_passage,max_deadline, max_vitesse, MinEnergie,VitesseEnregistrer);
                nbre_passage[indice_etat_suivant_reduit][0]++;
                
                // @TODO Un seul pas de Value Iteration Bellman
                // E(x) = min(s\in S) ( Power(s) + \sum_y P(x,s,y) E(y) )
                // nouvelleEnergie = calculMinEnergie(indice_etat_suivant_reduit,Energie,action);
                
                // @DONE test sur vitesse_OA et vitesse_OA + 1
                vitesse_OA = calcul_vitesse_OA(Espace_detat_reduit_appris[indice_etat_courant_reduit]);
                vitesse_OAplus = vitesse_OA + 1;
                
                energieProvOA = cout_nrj_learning(vitesse_OA, max_vitesse, vitesse_OA);
                energieProvOAplus = cout_nrj_learning(vitesse_OAplus, max_vitesse, vitesse_OA);
                
                // \forall x, on utilise s_OA
                for (int x; x<Espace_detat_reduit_appris.size();x++) {
                        // \forall y
                        for (int y; y<Espace_detat_reduit_appris.size(); y++) {
                                vector<int> triplet_state; triplet_state.push_back(x); triplet_state.push_back(vitesse_OA); triplet_state.push_back(y);
                                std::vector<vector<int> >::iterator it = find(Matrice_transition_generale.begin(),Matrice_transition_generale.end(), triplet_state);
                                int pos = (int)(distance(Matrice_transition_generale.begin(),it));
                                energieProvOA += Associated_State_counter[pos];
                        }
                }
                
                // @TODO Parcourir la matrice de probabilité
                energieProvOA = cout_nrj_learning(vitesse_OA, max_vitesse, vitesse_OA);
                EnergieStock.push_back(energieProvOA);
                
                
                value = (double)(*min_element(Energie[indice_etat_suivant_reduit].begin(), Energie[indice_etat_suivant_reduit].end()));
                position = (int)(min_element(Energie[indice_etat_suivant_reduit].begin(), Energie[indice_etat_suivant_reduit].end())-Energie[indice_etat_suivant_reduit].begin());
                vitesse_apprise=position;
                Energie[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] = (1-learning_rate)*Energie[indice_etat_courant_reduit][vitesse_apprise-VitesseMin[indice_etat_courant_reduit]] + learning_rate*(cout_nrj_learning((double)vitesse_apprise,max_vitesse,VitesseMin[indice_etat_courant_reduit])+discount_factor*nouvelleEnergie);
                
                
                // @TODO Reestimation de P, la matrice de transition
                // Update de la matrice P par crétion dune case pour matrice P(x,s,y)
                
                
        }
        
        
        return 0;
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
        return(ceil(*max_element(pente.begin(), pente.end())));
}

int calcul_OA_espace_gen(vector<int> & etat) {
        vector<double> pente(1,0); // Remarque taille de letat toujours pair par construction
        for (int i=0; i<etat.size(); i++) {
                if (etat[i]!=0)
                        pente.push_back((double)(etat[i])/(i+1));
        }
        return(ceil(*max_element(pente.begin(), pente.end())));
}


/********************************************************************************/
/**** Changment detat pour espace detat compact (saut_i,d_i)    ******************/
/*** Entrée: Etat vector<int>, job arrivee et vitesse                         ***/
/*** Sortie: Etat suivant vector<int>                                         ***/
/********************************************************************************/
int Changement_Etat_Espace_Compact(vector<int> etat_prec, vector<int> & etat_suiv, int vitesse_courante, int ct, int dt) {
        // @TODO à faire pour le mult-job en arrivée ???
        bool affiche=false;
        //        if (false)
        //                cout << "etat_courant " << etat_prec << "  " << vitesse_courante << "  (" << ct << "," << dt << ")" << endl;
        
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
        
        if (affiche)
                cout << "etat_prec/shift " << etat_prec << endl;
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
        //        if (false)
        //                cout << "etat_suivant " << etat_prec << endl;
        etat_suiv = etat_prec;
        return 0;
}

/*** Calcul de l'indice d'Energie minimale à état fixé, retourne la position de lenergie en 0 ou 1 ***/
int MinEnergie(unordered_map<size_t,vector<double> > & Energie_TableHachage, size_t hash_etat_courant) {
        int indice_position;
        //        if (Energie_TableHachage[hash_etat_courant].size()>1) {
        vector<double>::iterator itcurrent = min_element(Energie_TableHachage[hash_etat_courant].begin(),Energie_TableHachage[hash_etat_courant].end());
        int distance_itcurrent = (int)(distance(Energie_TableHachage[hash_etat_courant].begin(),itcurrent));
        
        indice_position = distance_itcurrent;
        
        //                // compare les energie lié à chaque vitesse vOA et vOA+1
        //                if (Energie_TableHachage[hash_etat_courant][1] >= Energie_TableHachage[hash_etat_courant][0]) {
        //                        indice_position = 0;
        //                } else {
        //                        indice_position = 1;
        //                }
        //                if (indice_position!= distance_itcurrent)
        //                        cout << "stop" << endl;
        //        } else { // pas de choix de vitesse
        //                indice_position = 0;
        //        }
        return indice_position;
}

/********************************************************************************/
/**** QLearning_espace_compact    ***********************************************/
/** 1) Utilisation Espace compact (saut_i,d_i)                                 **/
/** 2) Qlearning Apprentissage des vitesses et des Etats, unordered_map + LRU  **/
/** 3) SoftMAx condition                                                       **/
/********************************************************************************/
bool compare(std::pair<size_t ,int> i, pair<size_t, int> j) {
        return i.second < j.second;
}

int QLearning_espace_compact(int nb_vitesses, mt19937 generator,uniform_real_distribution<double> dis, double discount_factor,int max_deadline,int max_size,int max_period, map<int, vector<Job> > matrix_job, int nb_simulation_apprentissage, vector<int> EnsembleVitesses, unordered_map<size_t,int> & VitesseChoisie_TableHachage, unordered_map<size_t,vector<int> > & Etat_TableHachage, unordered_map<size_t,int> & NbrePassage_TableHachage, vector<vector<double>> & espaceVI, vector<double> & vitesseVI) {
        //        bool affiche = false;
        
        int max_vitesse = 20;
        // size_t special type for key in hash function
        //        unordered_map<size_t,vector<int> > EspaceDetat_TableHachage;
        unordered_map<size_t,vector<double> > Energie_TableHachage;
        unordered_map<size_t,vector<int> > Vitesses_TableHachage; //, Etat_TableHachage;
        //unordered_map<size_t,int> NbrePassage_TableHachage;//, VitesseChoisie_TableHachage;
        
        unordered_map<size_t, vector<double> > EnergieSave_TableHachage; vector<double> EnergieSave; EnergieSave.push_back(0);
        unordered_map<size_t, vector<int> > VitessesChoisie_TableHachage; vector<int> VitesseChoisie; VitesseChoisie.push_back(0);
        
        double energie_OA_tot = 0, energie_Qlearning_tot = 0, learning_factor;
        
        vector<vector<int> > job_arrive; int ct,dt;
        
        vector<int> etat_courant(2,0), etat_suivant, etat_courant_OA(2,0), etat_suivant_OA, deadline_res, taille_res;
        vector<double> etat_courant_VI(max_deadline,0), etat_suivant_VI;
        int vitesse_considere = 0, vitesse_apprise_OA = 0, vitesse_VI=0;
        std::unordered_map<size_t,vector<double> >::const_iterator it;
        
        // Choix sur le type de clé
        size_t hash_etat_courant = boost::hash_value(etat_courant), hash_etat_suivant;
        
        vector<double> Energie_int; Energie_int.push_back(cout_nrj_learning(vitesse_considere, vitesse_considere, vitesse_considere));
        Energie_TableHachage[hash_etat_courant] = Energie_int;
        vector<int> Vitesses_int; Vitesses_int.push_back(vitesse_considere);
        Vitesses_TableHachage[hash_etat_courant] = Vitesses_int;
        NbrePassage_TableHachage[hash_etat_courant] = 1;
        Etat_TableHachage[hash_etat_courant] = etat_courant;
        
        int i=0, vitesse_apprise, indice_position=0,indice_position_suiv,vitesse_OA;
        double epsilon;//epsilon_value;
        int value=0;
        bool randomPart = false;
        //        double energiePrec_Qlearning_tot=10000, energiePrec_OA_tot= 10000;
        vector<double> ComparaisonEnergieTotOAQlearning;
        vector<double>::iterator itcurrent;
        
        vector<double> OAvsQlEnergieComparisonWithTime;
        vector<vector<double> > Vector_OAvsQlEnergieComparisonWithTime;
        // @TODO CHANGER LES PARAMETRES POUR LA SIMU
        nb_simulation_apprentissage = 1000; // 100000
        int simuRandMax = 10; //20
        int simu_pathMax = 10;
        vector<double> Path_OAvsQlEnergieComparisonWithTime;
        for (int i=0; i<simuRandMax; i++) {
                Path_OAvsQlEnergieComparisonWithTime.push_back(0);
        }
        int AdditionsIterationsRealiser=0;
        
        double discount_factorRand, RegretQl = 0, RegretOA =0,CoutVITot = 0;
        vector<vector<double> > VectorRegretQl, VectorRegretOA, VectorPositionArret;
        
        vector<double> ParIterQl,ParIterOA;
        vector<double> InitRegret(1,0);
        vector<double> Add_simuRandMax;
        for (int i=0; i<10; i++) {
                Add_simuRandMax.push_back(i*100);
        }
        
        int EnergieTotOA = 0; vector<int> ResEnergieTotOA,ResEnergieTotQl, ResEnergieTotVI;
        int EnergieTotQl = 0;
        int EnergieTotVI = 0;
        
        bool nodiscount = true;
        
        // @TODO faire pour 999 - 1000
        for (int simuRandMaxi = 0; simuRandMaxi<10; simuRandMaxi++) {
                RegretQl = 0; RegretOA =0;
                EnergieTotOA = 0;
                EnergieTotQl = 0;
                EnergieTotVI = 0;
                
                //                simuRandMax = Add_simuRandMax[simuRandMaxi];
                simuRandMax = simuRandMaxi;
                //                cout << "SimuRandMax: " << simuRandMax << endl;
                
                //                VectorRegretQl.erase(VectorRegretQl.begin(),VectorRegretQl.end());
                //                VectorRegretOA.erase(VectorRegretOA.begin(), VectorRegretOA.end());
                //                VectorPositionArret.erase(VectorPositionArret.begin(), VectorPositionArret.end());
                //                
                //                for (int simu_rand = 0; simu_rand < simuRandMax; simu_rand++) {
                //                        VectorRegretQl.push_back(InitRegret);
                //                        VectorRegretOA.push_back(InitRegret);
                //                        VectorPositionArret.push_back(InitRegret);
                //                }
                
                // 100 simus pour calculer l'esperance 
                for (int simu_path = 0; simu_path < simu_pathMax; simu_path++) {
                        
                        // Remise à zero des paramètres
                        vitesse_considere = 0;
                        etat_courant.erase(etat_courant.begin(),etat_courant.end());
                        etat_courant.push_back(0);etat_courant.push_back(0);
                        etat_courant_OA.erase(etat_courant_OA.begin(),etat_courant_OA.end());
                        etat_courant_OA.push_back(0);etat_courant_OA.push_back(0);
                        
                        etat_courant_VI.erase(etat_courant_VI.begin(),etat_courant_VI.end());
                        for (int nbdeadline=0; nbdeadline<max_deadline; nbdeadline++)
                                etat_courant_VI.push_back(0);
                        
                        hash_etat_courant = boost::hash_value(etat_courant);
                        
                        Energie_TableHachage.clear();
                        Energie_int.clear();
                        Energie_int.push_back(cout_nrj_learning(vitesse_considere, vitesse_considere, vitesse_considere));
                        Energie_TableHachage[hash_etat_courant] = Energie_int;
                        Vitesses_TableHachage.clear();
                        Vitesses_int.clear();
                        Vitesses_int.push_back(vitesse_considere);
                        Vitesses_TableHachage[hash_etat_courant] = Vitesses_int;
                        NbrePassage_TableHachage.clear();
                        NbrePassage_TableHachage[hash_etat_courant] = 1;
                        Etat_TableHachage.clear();
                        Etat_TableHachage[hash_etat_courant] = etat_courant;
                        // 20 simu ou l'on améliore au fur et a mesure le resultat, diminue l'influence du premier pas.
                        for (int simu_rand = 0; simu_rand < simuRandMax; simu_rand++) {
                                i=0;
                                //                                // @TODO A enlever: GRAINE INITIALIS2 pour test
                                //                                srand(4); generator.seed(123);
                                
                                /** Remise à 0 de l'etat courant **/
                                //                                vitesse_apprise = 0; vitesse_apprise_OA = 0; vitesse_VI=0;
                                energie_OA_tot=0; energie_Qlearning_tot=0; CoutVITot=0;
                                
                                // remise à zéro du processus 
                                etat_courant.erase(etat_courant.begin(),etat_courant.end());
                                etat_courant.push_back(0);etat_courant.push_back(0);
                                etat_courant_OA.erase(etat_courant_OA.begin(),etat_courant_OA.end());
                                etat_courant_OA.push_back(0);etat_courant_OA.push_back(0);
                                etat_courant_VI.erase(etat_courant_VI.begin(),etat_courant_VI.end());
                                for (int nbdeadline=0; nbdeadline<max_deadline; nbdeadline++)
                                        etat_courant_VI.push_back(0);
                                
                                // Mise a jour du epsilon-greedy et learning_factor
                                for (unordered_map<size_t,int>::iterator it = NbrePassage_TableHachage.begin(); it != NbrePassage_TableHachage.end(); it++)
                                        it->second = 1;
                                
                                hash_etat_courant = boost::hash_value(etat_courant);
                                while(i<nb_simulation_apprentissage) {// && (abs(energie_Qlearning_tot - energiePrec_Qlearning_tot) > 0.000001 || abs(energie_OA_tot - energiePrec_OA_tot) > 0.000001)) {
                                        double valueRand=rand()/(double)RAND_MAX;
                                        
                                        // @DONE probabilité de fin du système, on passe à la simulation suivante, 1 - discount_factor
                                        if (nodiscount) {
                                                discount_factorRand = valueRand;
                                                if (discount_factorRand > discount_factor) {
                                                        AdditionsIterationsRealiser+=i;
                                                        //                                                        VectorPositionArret[simu_rand][0] += i; // ajout à chaque pas pour chaque chemin le total de visite
                                                        break;
                                                }
                                        }
                                        
                                        // @TODO Choisir Action from S utilisant politique de Q avec SoftMax
                                        //                                        epsilon = (double)1/(double)(1+exp(Energie_TableHachage[hash_etat_courant][1]-Energie_TableHachage[hash_etat_courant][0])); // proba de prendre sOA + 1
                                        epsilon = 1/(double)pow((double)(NbrePassage_TableHachage[hash_etat_courant]),(double)2/(double)3);
                                        //                                        epsilon = 0.3;
                                        
                                        if (valueRand <= epsilon) { // RANDOM
                                                double test = valueRand;
                                                if (nb_vitesses == 2) {
                                                        /*** Cas 2 vitesses: OA, OA+1 ***/
                                                        if (test>0.5) { value = 0; } else { value = 1; }
                                                        randomPart = true;
                                                        if (Vitesses_TableHachage[hash_etat_courant].size()>1) {
                                                                vitesse_apprise = Vitesses_TableHachage[hash_etat_courant][value];
                                                        } else {
                                                                value = 0;
                                                                vitesse_apprise = Vitesses_TableHachage[hash_etat_courant][value];
                                                        }
                                                } else if (nb_vitesses == 3) {
                                                        /*** Cas 3 vitesses: OA, OA+1, OA+2 ***/
                                                        if (test>2/(double)3) { value = 0; } else if (test <= 1/(double)3){ value = 2; } else { value=1; }
                                                        randomPart = true;
                                                        if (Vitesses_TableHachage[hash_etat_courant].size()==3) {
                                                                vitesse_apprise = Vitesses_TableHachage[hash_etat_courant][value];
                                                        } else if (Vitesses_TableHachage[hash_etat_courant].size()==2) {
                                                                if (test>0.5) { value = 0; } else { value = 1; }
                                                                vitesse_apprise = Vitesses_TableHachage[hash_etat_courant][value];
                                                        } else {
                                                                value = 0;
                                                                vitesse_apprise = Vitesses_TableHachage[hash_etat_courant][value];
                                                        }
                                                } else {
                                                        cout << "Nb vitesses trop important" << endl;
                                                }
                                                
                                                //                                                cout << "RANDOM" << endl;
                                        } else { // CHOIX du MIN
                                                itcurrent = min_element(Energie_TableHachage[hash_etat_courant].begin(),Energie_TableHachage[hash_etat_courant].end());
                                                indice_position = (int)(distance(Energie_TableHachage[hash_etat_courant].begin(),itcurrent));
                                                vitesse_apprise = Vitesses_TableHachage[hash_etat_courant][indice_position];
                                                //                                                cout << "Plus petite vitesse: " << vitesse_apprise << endl;
                                                //                                                if (indice_position>0)
                                                //                                                        cout << "CHOIX DE OA+1" << endl;
                                        }
                                        VitesseChoisie_TableHachage[hash_etat_courant] = vitesse_apprise;
                                        
                                        // Cout calcul energie total actualisé
                                        if (nodiscount) {
                                                energie_Qlearning_tot += cout_nrj_learning(vitesse_apprise, max_vitesse,0);
                                        } else {
                                                energie_Qlearning_tot +=  pow(discount_factor,i) * cout_nrj_learning(vitesse_apprise, max_vitesse,0);
                                        }
                                        
                                        /*** NOUVEAU JOB (ct,dt) ***/
                                        job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
                                        ct=job_arrive[0][0]; dt=job_arrive[1][0];
                                        
                                        bool afficheQl = false;
                                        if (afficheQl) {
                                                cout << etat_courant;
                                                cout << "vitesse = " << vitesse_apprise  << " et J = (" << ct << "," << dt << ")" << endl;
                                        }
                                        
                                        /** Changement d'etat          **/
                                        if (afficheQl)
                                                cout << "etat_courant Ql " << etat_courant << " " << vitesse_apprise << "vs OA=" << calcul_OA_espace_compact(etat_courant) << " (" << ct << "," << dt << ")" << endl;
                                        Changement_Etat_Espace_Compact(etat_courant,etat_suivant,vitesse_apprise,ct,dt);
                                        if (afficheQl)
                                                cout << "etat_suivant Ql " << etat_suivant << endl;
                                        
                                        /** Analyse etat_suivant       **/
                                        // Si present recupere son hash, sinon rajout dand la map
                                        hash_etat_suivant = boost::hash_value(etat_suivant);
                                        it = Energie_TableHachage.find(hash_etat_suivant);
                                        
                                        if (it==Energie_TableHachage.end()) {
                                                // @DONE Ajout dans la table de hachage
                                                Energie_int.erase(Energie_int.begin(), Energie_int.end());
                                                Vitesses_int.erase(Vitesses_int.begin(), Vitesses_int.end());
                                                vitesse_OA = calcul_OA_espace_compact(etat_suivant);
                                                double max_w = 0;
                                                for (int max_wk=0; max_wk<etat_suivant.size(); max_wk++) {
                                                        max_w += etat_suivant[max_wk];
                                                        max_wk++;
                                                }
                                                // @TODO changer de sOA + 1 à la vitesse immédiatement supérieur à sOA dans lensemble des vitesses du processeur
                                                Vitesses_int.push_back(vitesse_OA);
                                                Energie_int.push_back(cout_nrj(vitesse_OA,max_vitesse));//+cout_nrj(8,max_vitesse)*discount_factor/(1-discount_factor)
                                                if (vitesse_OA+1 <= max_w) {
                                                        Vitesses_int.push_back(vitesse_OA+1);
                                                        Energie_int.push_back(cout_nrj(vitesse_OA+1,max_vitesse));//+cout_nrj(8,max_vitesse)*discount_factor/(1-discount_factor)
                                                }
                                                if (nb_vitesses == 3 && vitesse_OA+2 <= max_w) {
                                                        Vitesses_int.push_back(vitesse_OA+2);
                                                        Energie_int.push_back(cout_nrj(vitesse_OA+2,max_vitesse));//+cout_nrj(8,max_vitesse)*discount_factor/(1-discount_factor)
                                                }
                                                
                                                //                        Energie_int.push_back(cout_nrj_learning(vitesse_OA, max_vitesse, vitesse_OA)/(1-discount_factor));Energie_int.push_back(cout_nrj_learning(vitesse_OA+1, max_vitesse, vitesse_OA)/(1-discount_factor));
                                                Energie_TableHachage[hash_etat_suivant] = Energie_int;
                                                Vitesses_TableHachage[hash_etat_suivant] = Vitesses_int;
                                                NbrePassage_TableHachage[hash_etat_suivant] = 1;
                                                Etat_TableHachage[hash_etat_suivant] = etat_suivant;
                                                VitesseChoisie_TableHachage[hash_etat_suivant] = Vitesses_int[0];
                                                indice_position_suiv = 0;
                                                EnergieSave_TableHachage[hash_etat_suivant] = EnergieSave;
                                                VitessesChoisie_TableHachage[hash_etat_suivant] = VitesseChoisie;
                                        } else {
                                                // @DONE calcul de lenergie minimale (calcul de la position)
                                                itcurrent = min_element(Energie_TableHachage[hash_etat_suivant].begin(),Energie_TableHachage[hash_etat_suivant].end());
                                                indice_position_suiv = (int)(distance(Energie_TableHachage[hash_etat_suivant].begin(),itcurrent));
                                                
                                                NbrePassage_TableHachage[hash_etat_suivant]+=1;
                                        }
                                        
                                        /*** LEARNING FACTOR ***/
                                        learning_factor = 1/(double)(pow((double)(NbrePassage_TableHachage[hash_etat_courant]),0.85));
                                        // @TODO mettre le learning factor cst
                                        //                                        learning_factor = 0.3;
                                        
                                        if (randomPart) { indice_position = value; randomPart = false; }
                                        
                                        Energie_TableHachage[hash_etat_courant][indice_position] = (1-learning_factor) * Energie_TableHachage[hash_etat_courant][indice_position] + learning_factor * (cout_nrj_learning((double)Vitesses_TableHachage[hash_etat_courant][indice_position],max_vitesse,0) + discount_factor * Energie_TableHachage[hash_etat_suivant][indice_position_suiv]);
                                        
                                        // @TODO calcul de la vitesse de OA de manière séparé
                                        vitesse_apprise_OA = calcul_OA_espace_compact(etat_courant_OA);
                                        Changement_Etat_Espace_Compact(etat_courant_OA,etat_suivant_OA,vitesse_apprise_OA,ct,dt);
                                        
                                        if (afficheQl) {
                                                cout << "=> ComparaisonVitesse:  " << vitesse_apprise_OA << "  " << vitesse_apprise << endl;
                                                cout << Energie_TableHachage[hash_etat_courant] << endl;
                                        }
                                        
                                        if (nodiscount) {
                                                energie_OA_tot += cout_nrj_learning(vitesse_apprise_OA, max_vitesse,0);
                                        } else {
                                                energie_OA_tot += pow(discount_factor,i) * cout_nrj_learning(vitesse_apprise_OA, max_vitesse,0);
                                        }
                                        
                                        vector<vector<double> >::iterator it = find(espaceVI.begin(), espaceVI.end(), etat_courant_VI);
                                        if (it== espaceVI.end())
                                                return -1;
                                        int dist = (int) distance(espaceVI.begin(), it);
                                        vitesse_VI = vitesseVI[dist];
                                        
                                        if (nodiscount) {
                                                CoutVITot += cout_nrj_learning(vitesse_VI, max_vitesse,0);
                                        } else {
                                                CoutVITot += pow(discount_factor,i) * cout_nrj_learning(vitesse_VI, max_vitesse,0);
                                        }
                                        
                                        etat_suivant_VI = espaceVI[recherche_etat_suiv(dist,dt,ct,vitesse_VI,espaceVI)];
                                        
                                        
                                        // @TODO Rajout du calcul de l'energie de OA moyenne
                                        //                                if (i%100000==0)
                                        //                cout << "Vitesse Moyenne Qlearning: " << energie_Qlearning_tot << "  et OA: " <<  energie_OA_tot << endl;
                                        
                                        //                cout << "Vitesse Moyenne Qlearning: " << energiePrec_Qlearning_tot << "  et OA: " <<  energiePrec_OA_tot << endl;
                                        //                cout << (abs(energie_Qlearning_tot - energiePrec_Qlearning_tot) > 0.000001 || abs(energie_OA_tot - energiePrec_OA_tot) > 0.000001) << endl;
                                        //                cout << "========" << endl;
                                        
                                        //                // Enregistrement des valeurs d'Energie et De vitesses au cours du temps
                                        //                for (unordered_map<size_t, vector<double> >::iterator it = EnergieSave_TableHachage.begin(); it!=EnergieSave_TableHachage.end(); it++) {
                                        //                        vector<double>::iterator itcurrent = min_element(Energie_TableHachage[it->first].begin(),Energie_TableHachage[it->first].end());
                                        //                        int distance_itcurrent = (int)(distance(Energie_TableHachage[it->first].begin(),itcurrent));
                                        //                        
                                        //                        it->second.push_back(Energie_TableHachage[it->first][distance_itcurrent]);
                                        //                        VitessesChoisie_TableHachage[it->first].push_back(VitesseChoisie_TableHachage[it->first]);
                                        //                }
                                        
                                        //                        if ((energie_OA_tot - energie_Qlearning_tot)/energie_Qlearning_tot <100)
                                        //                                ComparaisonEnergieTotOAQlearning.push_back(100*(energie_OA_tot - energie_Qlearning_tot)/energie_Qlearning_tot);
                                        
                                        etat_courant = etat_suivant;
                                        hash_etat_courant = hash_etat_suivant;
                                        etat_courant_OA = etat_suivant_OA;
                                        etat_courant_VI = etat_suivant_VI;
                                        i++;
                                        //                                        cout << "NbreIterationQlearning: " << i << " |Discount " << nodiscount << " |Simu: " << simu_rand << " |OA=> " << energie_OA_tot << " |VI=> " << CoutVITot << " |Ql=> " << energie_Qlearning_tot << endl;
                                        //                                        cout << endl;
                                }
                                //                        cout << 100*(energie_OA_tot - energie_Qlearning_tot)/energie_Qlearning_tot << endl;
                                //                        OAvsQlEnergieComparisonWithTime.push_back(100*(energie_OA_tot - energie_Qlearning_tot)/energie_Qlearning_tot);
                                //                                if (energie_Qlearning_tot!=0) {
                                //                                        Path_OAvsQlEnergieComparisonWithTime[simu_rand] += 100*(energie_OA_tot - energie_Qlearning_tot)/energie_Qlearning_tot;
                                //                                } else {
                                //                                        Path_OAvsQlEnergieComparisonWithTime[simu_rand] += 100*(energie_OA_tot);
                                //                                }
                                RegretQl += energie_Qlearning_tot - CoutVITot;
                                RegretOA += energie_OA_tot - CoutVITot;
                                EnergieTotOA += energie_OA_tot;
                                EnergieTotQl += energie_Qlearning_tot;
                                EnergieTotVI += CoutVITot;
                                
                                //                                cout << "NbreIterationQlearning: " << i << " |Discount " << nodiscount << " |Simu: " << simu_rand << " |OA=> " << energie_OA_tot << " |VI=> " << CoutVITot << " |Ql=> " << energie_Qlearning_tot << endl;
                                //                                cout << endl;
                                //                                for (unordered_map<size_t, vector<double> >::iterator it = Energie_TableHachage.begin(); it!=Energie_TableHachage.end(); it++) {
                                //                                        cout <<  Etat_TableHachage[it->first];
                                //                                        cout << " => Energie passage: " << Energie_TableHachage[it->first];
                                //                                        cout << "nbre passage " << NbrePassage_TableHachage[it->first] << endl;
                                //                                }
                                
                                //VectorRegretQl[simu_rand][0] += RegretQl;
                                //VectorRegretOA[simu_rand][0] += RegretOA;
                                //                                for (unordered_map<size_t, vector<double> >::iterator it = EnergieSave_TableHachage.begin(); it!=EnergieSave_TableHachage.end(); it++) {
                                //                                        cout <<  Etat_TableHachage[it->first];
                                //                                        cout << " => Energie passage: " << Energie_TableHachage[it->first];
                                //                                        cout << "nbre passage " << NbrePassage_TableHachage[it->first];
                                //                                }
                                //                                cout << " ================================= " <<  simu_rand << endl;
                                //                                cout << endl;cout << endl;
                        }
                }
                //                cout << "Regret Ql vs VI: " << RegretQl/((double)simu_pathMax*simuRandMax) << endl;
                //                cout << "Regret OA vs VI: " << RegretOA/((double)simu_pathMax*simuRandMax) << endl;
                //                for (vector<vector<double> >:: iterator it = VectorPositionArret.begin(); it != VectorPositionArret.end(); it++)
                //                        *it = *it/((double)simu_pathMax);
                //                
                //                //                for (int i=1; i<VectorPositionArret.size(); i++) {
                //                //                        VectorPositionArret[i][0] += VectorPositionArret[i-1][0];
                //                //                }
                //                //                cout << "position Arret " << endl;
                //                //                for (int i=0; i<VectorPositionArret.size(); i++)
                //                //                        cout << VectorPositionArret[i][0] << ",";
                //                //                cout << endl;
                //                for (int i=0; i<VectorRegretOA.size(); i++)  {
                //                        VectorRegretOA[i][0] = VectorRegretOA[i][0]/((double)simu_pathMax*simuRandMax);
                //                        VectorRegretQl[i][0] = VectorRegretQl[i][0]/((double)simu_pathMax*simuRandMax);
                //                }
                //                //        VectorRegretOA = VectorRegretOA/((double)simu_pathMax*simuRandMax);
                //                //        VectorRegretQl = VectorRegretQl/((double)simu_pathMax*simuRandMax);
                //                cout << simuRandMax << endl;
                //                cout << "RegretOA: " << endl;
                //                for (int i=0; i<VectorRegretOA.size(); i++)
                //                        cout  << VectorRegretOA[i][0]  << "," ;
                //                cout << endl;
                //                cout << "RegretQL: " << endl;
                //                for (int i=0; i<VectorRegretQl.size(); i++)
                //                        cout << VectorRegretQl[i][0] << ",";
                //                cout << endl;
                //                double somme=0;
                //                for (int i=0; i<VectorRegretQl.size(); i++)
                //                        somme += VectorRegretQl[i][0];
                ParIterQl.push_back(RegretQl);
                //                somme=0;
                //                for (int i=0; i<VectorRegretOA.size(); i++)
                //                        somme += VectorRegretOA[i][0];
                ParIterOA.push_back(RegretOA);
                ResEnergieTotOA.push_back(EnergieTotOA);
                ResEnergieTotQl.push_back(EnergieTotQl);
                ResEnergieTotVI.push_back(EnergieTotVI);
        }
        //        // @TODO DECOMMENTER POUR AVOIR LES RESULTATS
        //        cout << "OA: " << endl;
        //        for (int i=0;i<ParIterOA.size(); i++) {
        //                cout << ParIterOA[i] << " ,";
        //        }
        //        cout << endl;
        //        cout << "Ql" << endl;
        //        for (int i=0;i<ParIterQl.size(); i++) {
        //                cout << ParIterQl[i] << " ,";
        //        }
        //        cout << endl;
        //        cout << "==== Energie Totale ====" << endl;
        //        cout << "EnergieOA" << endl;
        //        for (int i=0;i<ResEnergieTotOA.size(); i++) {
        //                cout << ResEnergieTotOA[i] << " ,";
        //        }
        //        cout << endl;
        //        cout << "EnergieQL" << endl;
        //        for (int i=0;i<ResEnergieTotQl.size(); i++) {
        //                cout << ResEnergieTotQl[i] << " ,";
        //        }
        //        cout << endl;
        //        cout << "EnergieVI" << endl;
        //        for (int i=0;i<ResEnergieTotVI.size(); i++) {
        //                cout << ResEnergieTotVI[i] << " ,";
        //        }
        //        cout << endl;
        
        
        //        for (int ij=0; ij < Path_OAvsQlEnergieComparisonWithTime.size(); ij++) {
        //                Path_OAvsQlEnergieComparisonWithTime[ij] = Path_OAvsQlEnergieComparisonWithTime[ij]/(double)simu_pathMax;
        //        }
        //        cout << "Ql => " << nb_vitesses  << " Evolution au cours des iterations : " << Path_OAvsQlEnergieComparisonWithTime << endl;
        //        
        //        cout << "nb iter moyenne:  " << (double)AdditionsIterationsRealiser/(double)(simuRandMax*simu_pathMax) << endl;
        
        //        cout << "Ql => " << nb_vitesses << "  Comparaison OA vs Ql Asynchrone pour " << simuRandMax << " pour " << nb_simulation_apprentissage << " simulation et discount= " <<  discount_factor << " " << Path_OAvsQlEnergieComparisonWithTime[(int)(Path_OAvsQlEnergieComparisonWithTime.size())-1] << endl;
        //        cout << "Diff 100 * (OA-Q)/Q :  " << 100*(energie_OA_tot - energie_Qlearning_tot)/energie_Qlearning_tot << endl;
        //        cout << "les sommes  :  " << energie_Qlearning_tot << " < " << energie_OA_tot << endl;
        //        cout << "Nbre d'itération: " << i << endl;
        
        //        double somme2 = 0;
        //        vector<double> ValueAffiche;
        //        for (int ij = 0; ij < simu_pathMax; ij++) {
        //                for (int ij2 = 0; ij2 < simuRandMax; ij2++) {
        //                        somme2 += Vector_OAvsQlEnergieComparisonWithTime[ij][ij2];
        //                }
        //                ValueAffiche.push_back(somme2/(double)simuRandMax);
        //                somme2 = 0;
        //        }
        
        int PasDAnalyse=10000;
        
        bool courbeR = false;
        if(courbeR) {
                Fichier_EnregistrerCasMap_EspaceCompact(EnergieSave_TableHachage, VitessesChoisie_TableHachage, nb_simulation_apprentissage , PasDAnalyse);
        }
        bool affiche2 = false;
        if (affiche2)
                EnregistrerVector(ComparaisonEnergieTotOAQlearning, "OAvsQlearningCompactLearning");
        
        //        // @TODO DECOMMENTER POUR AVOIR LES RESULTATS
        //        cout << "% entre le max et le min de visites avec nb iterations: " << nb_simulation_apprentissage << endl;
        //        cout << "MIN visit etat = " << (*min_element(NbrePassage_TableHachage.begin(), NbrePassage_TableHachage.end(), compare)).second << endl;
        //        cout << "MAX visit etat = " << (*max_element(NbrePassage_TableHachage.begin(), NbrePassage_TableHachage.end(), compare)).second << endl;
        //        cout << "% detat visite = " << (*max_element(NbrePassage_TableHachage.begin(), NbrePassage_TableHachage.end(), compare)).second / (double)((*min_element(NbrePassage_TableHachage.begin(), NbrePassage_TableHachage.end(), compare)).second) << endl;;
        
        vector<vector<int> > espace_detat_bis2;
        vector<int> etat(3,0); //int vitesse = 0; //int pos = 0;
        for (std::unordered_map<size_t,vector<int> >::const_iterator itetat = Etat_TableHachage.begin(); itetat != Etat_TableHachage.end(); itetat++) {
                etat[0]=0;etat[1]=0;etat[2]=0;
                //                int j = (int)(itetat->second.size());
                for (int i=0; i<itetat->second.size(); i++) {
                        if (itetat->second[i+1]==1) {
                                etat[0]+=itetat->second[i];
                                etat[1]+=itetat->second[i];
                                etat[2]+=itetat->second[i];
                        }
                        if (itetat->second[i+1]==2) {
                                etat[1]+=itetat->second[i];
                                etat[2]+=itetat->second[i];
                        }
                        if (itetat->second[i+1]==3) {
                                etat[2]+=itetat->second[i];
                        }
                        i++;
                }
                espace_detat_bis2.push_back(etat);
        }
        
        //        int j=0;
        //        for (unordered_map<size_t, vector<double> >::iterator it = EnergieSave_TableHachage.begin(); it!=EnergieSave_TableHachage.end(); it++) {
        //                cout <<  espace_detat_bis2[j];
        //                cout << " => nb passage: " << Energie_TableHachage[it->first] << endl;;
        //                j++;
        //        }
        //
        //        /*** Parcours de lespace detat et determine la vitesse a appliquer ***/
        //        cout << endl;
        //        
        //        std::unordered_map<size_t,vector<double> >::const_iterator it2 = Energie_TableHachage.begin();
        //        std::unordered_map<size_t,vector<int> >::const_iterator it3 = Vitesses_TableHachage.begin();
        //        std::unordered_map<size_t,int>::const_iterator it4 = VitesseChoisie_TableHachage.begin();
        //        unordered_map<size_t,int>::const_iterator it5 = NbrePassage_TableHachage.begin();
        //        int compt=0;
        
        //        cout << "TAILLE de lespace detat appris: " << (int)Etat_TableHachage.size() << endl;
        //        for (std::unordered_map<size_t,vector<int> >::const_iterator it = Etat_TableHachage.begin(); it != Etat_TableHachage.end(); it++) {
        //                //                if (it3->second[0]<it4->second) { // cas OA diff de vitesse choisie par Qlearning
        //                if (it->second[0]==1 && it->second[1]==2 && it->second[2]==4 && it->second[3]==3) {
        //                        cout << "=============== Etat courant ================" << endl;
        //                        Affiche((*it).second); cout << endl;
        //                        cout << "vitesse choisie " << it4->second << "  vs " <<  it3->second[0] << endl;
        //                        cout << "Energie:  "<< endl;
        //                        Affiche(it2->second);
        //                        cout << endl;
        //                        cout << "Nbre Passage: " << it5->second << endl;
        //                }
        //                compt++;
        //                //                }
        //                it4++;it5++;
        //                //                if (it2->second[0]<it2->second[1]) {
        //                //                        cout << "vitesse " << it3->second[0] << endl;
        //                //                } else {
        //                //                        cout << "vitesse " << it3->second[1] << endl;
        //                //                }
        //                //                cout << "=============== Etat ================" << endl;
        //                it2++; it3++;
        //        }
        //        cout << "nbre etat " << compt << endl;
        
        
        //        cout << "============================================= RESUME ESPACE COMPACT =============================================" << endl;
        //        std::unordered_map<size_t,vector<int> >::const_iterator itEtat = Etat_TableHachage.begin();
        //        std::unordered_map<size_t, int >::const_iterator itVitesseChoisie = VitesseChoisie_TableHachage.begin();
        //        for (std::unordered_map<size_t,vector<double> >::const_iterator it = Energie_TableHachage.begin(); it != Energie_TableHachage.end(); it++) {
        //                Affiche(itEtat->second); cout << endl;
        //                Affiche(it->second); cout << endl;
        //                cout << itVitesseChoisie->second << endl;
        //                cout << "=======" << endl;
        //                itEtat++;itVitesseChoisie++;
        //        }
        //        
        //        cout << endl;
        return 0;
}

double CalculLvalue(unordered_map<size_t,vector<double> > & Energie_TableHachage, unordered_map<size_t,vector<int> > & Vitesses_TableHachage, unordered_map<size_t,vector<int> > & Etat_TableHachage) {
        double valueLQEtat0 = 0;
        int max_vitesse = 20;
        // @TODO calcul value etat 0
        
        //        vector<double> EnergieOptimal,VitesseOptimal;
        
        boost::numeric::ublas::vector<double> EnergieOptimal(Etat_TableHachage.size(),0),VitesseOptimal(Etat_TableHachage.size(),0),CoutImmediat(Etat_TableHachage.size(),0);// IntroTest(Atest.size1(),0);
        boost::numeric::ublas::vector<size_t> res_size_t(Etat_TableHachage.size(),0);
        // \forall states
        // @TODO recherche de la valeur minimal dans Energie et donc la vitese
        int i = 0;
        for (unordered_map<size_t,vector<double> >::iterator it = Energie_TableHachage.begin(); it != Energie_TableHachage.end(); it++) {
                vector<double>::iterator it2 = min_element(Energie_TableHachage[(int)(it->first)].begin(),Energie_TableHachage[(int)(it->first)].end());
                EnergieOptimal[i] = *min_element(Energie_TableHachage[(int)(it->first)].begin(),Energie_TableHachage[(int)(it->first)].end());
                VitesseOptimal[i] = Vitesses_TableHachage[(int)(it->first)][(int)distance(Energie_TableHachage[(int)(it->first)].begin(), it2)];
                CoutImmediat[i] = cout_nrj(VitesseOptimal[i], max_vitesse);
                res_size_t[i] = it->first;
                i++;
        }
        
        boost::numeric::ublas::matrix<double> Identite = boost::numeric::ublas::identity_matrix<double>((int)Etat_TableHachage.size());
        boost::numeric::ublas::matrix<double> Transition_Matrix((int)Etat_TableHachage.size(),(int)Etat_TableHachage.size());
        
        //                for (int i=0; i<res_size_t.size(); i++) {
        //                vector<Job> test = matrix_jobBis[0];
        //                for (int ij=0; ij<test.size(); ij++) {
        //                        int index = Calcul_etat_suivant_espace_general_BIS(i,test[ij].deadline,test[ij].taille,VitesseGen[i], EspaceEtatTEST,VitesseMin,VitesseMax,Energie,nbre_passage, max_deadline, max_speeds, MinEnergie, VitesseEnregistrer);
        //                }
        //                
        //        }
        
        //        // @DONE CONSTRUCTION DE LA MATRICE DE CHANGEMENT DETAT
        //        for (int i=0; i<EspaceEtatTEST.size(); i++) {
        //                vector<Job> test = matrix_jobBis[0];
        //                for (int ij=0; ij<test.size(); ij++) {
        //                        int index = Calcul_etat_suivant_espace_general_BIS(i,test[ij].deadline,test[ij].taille,VitesseGen[i], EspaceEtatTEST,VitesseMin,VitesseMax,Energie,nbre_passage, max_deadline, max_speeds, MinEnergie, VitesseEnregistrer);
        //                        if (!(i < Proba_transition_matrix.size1() && index < Proba_transition_matrix.size2())) {
        //                                cout << "OUT OF BOUNDS for Pmatrix" << endl;
        //                        }
        //                        //                        if (!(i < Proba_transition_matrix.size1() && index < Proba_transition_matrix.size2())) {
        //                        //                                throw string("TOUS LES ETATS NON VISITES");
        //                        //                        }
        //                        Proba_transition_matrix(i,index) += test[ij].arrival_rate;
        //                }
        //        }
        //        //        cout << Proba_transition_matrix << endl;
        //        
        //        boost::numeric::ublas::matrix<double> Identite = boost::numeric::ublas::identity_matrix<double>((int)EspaceEtatTEST.size());
        //        boost::numeric::ublas::matrix<double> Resultat;
        //        
        //        Resultat = Proba_transition_matrix - Identite;
        //        for (int i=0; i<Resultat.size2(); i++) {
        //                Resultat(i,(int)(Resultat.size2())-1) = 1;
        //        }
        //        //        cout << Resultat << endl;
        //        
        //        boost::numeric::ublas::matrix<double> A2(Resultat);
        
        
        //
        
        
        return valueLQEtat0;
}

vector<double> CalculEnergieParEtat(int nb_vitesses, double discount_factor, map<int, vector<Job> > matrix_job, vector<vector<int> > & EspaceEtatTEST, vector<int> & VitesseGen, int max_speeds,vector<vector<int> > & espace_detat_initInt, int max_deadline, vector<int> PosEtat, vector<vector<int> > & espace_detat_bis2, vector<double> & PctEtatVisit, bool VI, vector<double> & EnergieOrdonnerProv_Specifique) {
        vector<double> VecteurCout;
        
        vector<int> VitesseMin, VitesseMax;
        vector<vector<double> >  Energie; vector<vector<int> >  nbre_passage;
        vector<vector<double> >  MinEnergie; vector<vector<double> >  VitesseEnregistrer;
        
        boost::numeric::ublas::matrix<double> Proba_transition_matrix((int)EspaceEtatTEST.size(),(int)EspaceEtatTEST.size());
        for (unsigned i = 0; i < Proba_transition_matrix.size1 (); ++ i)
                for (unsigned j = 0; j < Proba_transition_matrix.size2 (); ++ j)
                        Proba_transition_matrix (i, j) = 0;
        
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
        
        
        // @DONE CONSTRUCTION DE LA MATRICE DE CHANGEMENT DETAT
        for (int i=0; i<EspaceEtatTEST.size(); i++) {
                vector<Job> test = matrix_jobBis[0];
                for (int ij=0; ij<test.size(); ij++) {
                        int index = Calcul_etat_suivant_espace_general_BIS(i,test[ij].deadline,test[ij].taille,VitesseGen[i], EspaceEtatTEST,VitesseMin,VitesseMax,Energie,nbre_passage, max_deadline, max_speeds, MinEnergie, VitesseEnregistrer);
                        if (index >= EspaceEtatTEST.size() || i>=EspaceEtatTEST.size())
                                cout << "OUT OF BOUNDS for Pmatrix" << endl;
                        Proba_transition_matrix(i,index) += test[ij].arrival_rate;
                        // @TODO je pense remplacer par += EN TEST
                        //                        cout << "(" << i << "," << index << ")" << test[ij].arrival_rate << endl;
                }
        }
        
        boost::numeric::ublas::matrix<double> Identite = boost::numeric::ublas::identity_matrix<double>((int)EspaceEtatTEST.size());
        
        boost::numeric::ublas::matrix<double> Resultat;
        Resultat = Identite - discount_factor * Proba_transition_matrix;
        boost::numeric::ublas::matrix<double> A2(Resultat);
        
        typedef boost::numeric::ublas::permutation_matrix<std::size_t> pmatrix;
        pmatrix pm(A2.size1());
        // Creation du vecteur d'energie de la politique de vitesse
        boost::numeric::ublas::vector<double> EnergieVitessePolitique(VitesseGen.size());
        for (int i=0; i< VitesseGen.size(); i++) {
                EnergieVitessePolitique[i] = cout_nrj(VitesseGen[i], max_speeds);
        }
        
        // Resolution de A2 * J = Cout(pi)  avec A2 = I-beta*P
        boost::numeric::ublas::permutation_matrix<size_t> pm2(A2.size1());
        lu_factorize(A2, pm);
        lu_substitute(A2, pm, EnergieVitessePolitique);
        
        // #TODO PRINT Affichge energie par etat
        //        // AFFICHAGE RESULTAT POUR CHAQUE ETATS
        //        cout << "===> Cout de la politique pour chaque état:" << endl;
        //        for (int i=0; i<EnergieVitessePolitique.size(); i++) {
        //                cout << EnergieVitessePolitique[i] << "  =>  " << EspaceEtatTEST[i];
        //                //                        cout << EnergieVitessePolitique[i] << ",";
        //        }
        
        // #TODO PRINT
        //        // Affichage que pour les etats de VI visités par Qlearning
        //        if (VI) {
        //                for (int i=0; i<PosEtat.size(); i++) {
        //                        //                                cout << EnergieVitessePolitique[PosEtat[i]] << "  =>  " << EspaceEtatTEST[PosEtat[i]];
        //                        cout << EnergieVitessePolitique[PosEtat[i]] << ",";
        //                }
        //        }
        //        cout << endl;
        
        
        // @TODO comparer en fonction de l'ordre dans espaceInit
        
        //        // #TODO PRINT = afficher comparaison de letat et energie associe
        //        cout << "position de letat: et NOMBRE VITESSES: " << nb_vitesses << endl;
        //        vector<double> EnergieProvVI;
        //        for (int i=0; i<espace_detat_initInt.size(); i++) {
        //                vector<vector<int> >::iterator it = find(espace_detat_bis2.begin(),espace_detat_bis2.end(),espace_detat_initInt[i]);
        //                if (it!=espace_detat_bis2.end() && !VI) {
        //                        int dist = (int)distance(espace_detat_bis2.begin(),it);
        //                        cout << EnergieVitessePolitique[dist] << "       => ";
        //                        cout << espace_detat_initInt[i];
        //                        //                                cout << EnergieVitessePolitique[dist] << ",";
        //                }
        //                if (it!=espace_detat_bis2.end() && VI) {
        //                        cout << EnergieVitessePolitique[i] << "       => ";
        //                        cout << espace_detat_initInt[i];
        //                        //                                EnergieProvVI.push_back(EnergieVitessePolitique[i]);
        //                        //                                cout << EnergieVitessePolitique[i] << ",";
        //                }
        //        }
        //        cout << endl;
        
        // Affichage des vitesses choisies par Etat pour chaque politique
        //                // Calcul de la somme des couts des états pondéré par le nombre de visite de ces états/nb_simu_total_Qlearning dans le Qlearning
        //                size_t hash_etat_suivant;
        //                std::unordered_map<size_t,int>::const_iterator it_nb = NbrePassage_TableHachage.begin();
        //                double energie_avgQl = 0;
        //                for (int i=0; i<espace_detat_bis2.size(); i++) {
        //                        energie_avgQl += (double)((*it_nb).second)/(double)nb_simulation_apprentissage * EnergieVitessePolitique[i];
        //                        it_nb++;
        //                }
        //                cout << "energie_avgQl: " << energie_avgQl << endl;
        
        // @TODO Comparer le coût de la politique VI et la politique Qlearning
        // A cause de boost,meilleur solution surement
        vector<double> EnergieOrdonnerProv, EnergieOrdonner;
        vector<double> pctEtatVisitOrdonne,pctEtatVisitOrdonneProv;
        for (int i = 0; i< EnergieVitessePolitique.size(); i++) {
                EnergieOrdonnerProv.push_back(EnergieVitessePolitique[i]);
                pctEtatVisitOrdonneProv.push_back(PctEtatVisit[i]);
        }
        EnergieOrdonnerProv_Specifique = EnergieOrdonnerProv;
        
        for (int i=0; i<EnergieOrdonner.size(); i++) {
                cout << EspaceEtatTEST[i];
                cout << EnergieOrdonner[i] << endl;
        }
        
        /************ #TODO @ADD ************/
        // Code pour mettre dans l'ordre les états du vecteur value iteration pour les comparer 1 à 1
        PosEtat.erase(PosEtat.begin(), PosEtat.end());
        //        for (int i=0; i<PctEtatVisit.size(); i++) {
        //                if (PctEtatVisit[i] != 0) {
        //                        PosEtat.push_back(i);
        //                }
        //        }
        //
        //        vector<int> posEtatOrdonner;
        //        vector<int>::iterator itPosEtat = PosEtat.begin();
        //
        //        while (itPosEtat != PosEtat.end()) {
        //                itPosEtat = min_element(PosEtat.begin(), PosEtat.end());
        //                int dist = (int)distance(PosEtat.begin(), itPosEtat);
        //                if (VI) {
        //                        EnergieOrdonner.push_back(EnergieOrdonnerProv[PosEtat[dist]]);
        //                        //                        cout << EspaceEtatTEST[PosEtat[dist]];
        //                        //                        cout << EnergieOrdonnerProv[PosEtat[dist]] << endl;
        //                } else {
        //                        EnergieOrdonner.push_back(EnergieOrdonnerProv[dist]);
        //                        pctEtatVisitOrdonne.push_back(pctEtatVisitOrdonneProv[dist]);
        //                        //                        cout << EnergieOrdonnerProv[dist] << ",";
        //                }
        //                posEtatOrdonner.push_back(PosEtat[dist]);
        //
        //                PosEtat.erase(PosEtat.begin()+dist);
        //                if (VI) {
        //                        //                                EnergieOrdonnerProv.erase(EnergieOrdonnerProv.begin()+PosEtat[dist]);
        //                } else {
        //                        EnergieOrdonnerProv.erase(EnergieOrdonnerProv.begin()+dist);
        //                        pctEtatVisitOrdonneProv.erase(pctEtatVisitOrdonneProv.begin()+dist);
        //                }
        //                itPosEtat = PosEtat.begin();
        //        }
        //        if (VI) {
        //                vector<double> pctOrdonne;
        //                for (int i=0; i<posEtatOrdonner.size(); i++) {
        //                        double pctLocal = PctEtatVisit[posEtatOrdonner[i]];
        //                        pctOrdonne.push_back(pctLocal);
        //                }
        //                pctEtatVisitOrdonne = pctOrdonne;
        //        }
        //        double somme1 = 0;
        //        for (int i=0; i<pctEtatVisitOrdonne.size(); i++){
        //                somme1 += pctEtatVisitOrdonne[i];
        //        }
        //        //        cout << endl;
        //        //        cout << "somme1: " << somme1 << endl;
        //        somme1=0;
        //        if (VI) {
        
        //        cout << EnergieOrdonnerProv << endl;
        //        cout << pctEtatVisitOrdonneProv << endl;
        
        double somme1 = 0;
        for (int i=0; i<pctEtatVisitOrdonneProv.size(); i++) {
                somme1+=EnergieOrdonnerProv[i]*pctEtatVisitOrdonneProv[i];
        }
        //        cout << "======> Somme total Reel: " << somme1 << endl;
        
        vector<double> sortie;
        sortie.push_back(somme1);
        
        vector<int> test(max_deadline,0);
        vector<vector<int> >::iterator it = find(EspaceEtatTEST.begin(),EspaceEtatTEST.end(),test);
        if (it != EspaceEtatTEST.end()) {
                int dist = (int)(distance(EspaceEtatTEST.begin(), it));
                //                cout << "| CAS cout etat 0, v^pi(0) " << EnergieVitessePolitique[dist]<< " | " <<  endl;
                sortie.push_back(EnergieVitessePolitique[dist]);
        } else {
                cout << "ERROR!" << endl;
        }
        
        
        //        }
        //        cout << EnergieVitessePolitique << endl;
        //        cout << PctEtatVisit << endl;
        
        //        cout << "%%%%%%%>>> Position par Etats" << endl;
        //        Affiche(posEtatOrdonner); cout << endl;
        //        cout << "===> Pourcentage de visite par Etats: " << endl;
        //        Affiche(pctEtatVisitOrdonne); cout << endl;
        //        cout << "===> Energie par Etats" << endl;
        //        cout << EnergieOrdonner << endl;
        //        double somme=0;
        //        for (int i=0; i<pctEtatVisitOrdonne.size(); i++) {
        //                somme+=EnergieOrdonner[i]*pctEtatVisitOrdonne[i];
        //        }
        //        cout << "======> Somme total: " << somme << endl;
        //        cout << endl;
        return sortie;
}

//int get_elementMatrix( boost::numeric::ublas::matrix<double> const &m,int i,int j) {
//        return m(i,j);
//}

vector<double> Pct_Etat_visiter(int nb_vitesses, double discount_factor, map<int, vector<Job> > matrix_job, vector<vector<int> > & EspaceEtatTEST, vector<int> & VitesseGen, int max_speeds,vector<vector<int> > & espace_detat_initInt, int max_deadline, vector<int> PosEtat) {
        vector<double> VecteurCout;
        
        
        vector<int> VitesseMin, VitesseMax;
        vector<vector<double> >  Energie; vector<vector<int> >  nbre_passage;
        vector<vector<double> >  MinEnergie; vector<vector<double>>  VitesseEnregistrer;
        
        boost::numeric::ublas::matrix<double> Proba_transition_matrix((int)EspaceEtatTEST.size(),(int)EspaceEtatTEST.size());
        for (unsigned i = 0; i < Proba_transition_matrix.size1 (); ++ i)
                for (unsigned j = 0; j < Proba_transition_matrix.size2 (); ++ j)
                        Proba_transition_matrix (i, j) = 0;
        
        double sommeArrival = 0;
        for (int i=0; i<matrix_job[0].size(); i++)
                sommeArrival += matrix_job[0][i].arrival_rate;
        
        //        cout << Proba_transition_matrix << endl;
        
        map<int, vector<Job> > matrix_jobBis = matrix_job;
        // CAs ou un job peut être nul
        if (1-sommeArrival>0) {
                Job NewJob;
                NewJob.arrival_rate = 1-sommeArrival;
                NewJob.taille=0; NewJob.deadline=0;
                matrix_jobBis[0].push_back(NewJob);
        }
        
        // @DONE CONSTRUCTION DE LA MATRICE DE CHANGEMENT DETAT
        for (int i=0; i<EspaceEtatTEST.size(); i++) {
                vector<Job> test = matrix_jobBis[0];
                for (int ij=0; ij<test.size(); ij++) {
                        int index = Calcul_etat_suivant_espace_general_BIS(i,test[ij].deadline,test[ij].taille,VitesseGen[i], EspaceEtatTEST,VitesseMin,VitesseMax,Energie,nbre_passage, max_deadline, max_speeds, MinEnergie, VitesseEnregistrer);
                        if (!(i < Proba_transition_matrix.size1() && index < Proba_transition_matrix.size2())) {
                                cout << "OUT OF BOUNDS for Pmatrix" << endl;
                        }
                        //                        if (!(i < Proba_transition_matrix.size1() && index < Proba_transition_matrix.size2())) {
                        //                                throw string("TOUS LES ETATS NON VISITES");
                        //                        }
                        Proba_transition_matrix(i,index) += test[ij].arrival_rate;
                }
        }
        //        cout << Proba_transition_matrix << endl;
        
        boost::numeric::ublas::matrix<double> Identite = boost::numeric::ublas::identity_matrix<double>((int)EspaceEtatTEST.size());
        boost::numeric::ublas::matrix<double> Resultat;
        
        Resultat = Proba_transition_matrix - Identite;
        for (int i=0; i<Resultat.size2(); i++) {
                Resultat(i,(int)(Resultat.size2())-1) = 1;
        }
        //        cout << Resultat << endl;
        
        boost::numeric::ublas::matrix<double> A2(Resultat);
        
        //boost::numeric::ublas::matrix<double> product = prod(boost::numeric::ublas::trans(A2),A2);
        boost::numeric::ublas::matrix<double> invert(A2);
        
        typedef boost::numeric::ublas::permutation_matrix<std::size_t> pmatrix;
        // create a working copy of the input
        boost::numeric::ublas::matrix<double> Atest(A2);
        
        // create a permutation matrix for the LU-factorization
        pmatrix pm_2(Atest.size1());
        // perform LU-factorization
        double res = boost::numeric::ublas::lu_factorize(Atest,pm_2);
        if( res != 0 )
                cout << "error inverse" << endl;
        
        // create identity matrix of "inverse"
        invert.assign(boost::numeric::ublas::identity_matrix<double>(Atest.size1()));
        
        // backsubstitute to get the inverse
        boost::numeric::ublas::lu_substitute(Atest, pm_2, invert);
        
        boost::numeric::ublas::vector<double> IntroTest(Atest.size1(),0);
        IntroTest[(int)(IntroTest.size())-1]=1;
        
        boost::numeric::ublas::vector<double> Solution;
        Solution = boost::numeric::ublas::prod(IntroTest,invert);
        //        cout << Solution << endl;
        
        vector<double> sortie;
        double somme = 0;
        for (int i=0; i<Solution.size(); i++) {
                sortie.push_back(Solution[i]);
                somme += Solution[i];
        }
        if (somme != 1) {
                //                cout << "stop non egal à 1" << endl;
                somme=0;
                for (int i=0; i<sortie.size(); i++) {
                        if (sortie[i]<0) {
                                sortie[i]=0;
                        }
                        somme += sortie[i];
                }
                //                cout << sortie << endl;
                //                if (somme != 1) {
                //                        //                        cout << "stop" << endl;
                //                }
        }
        //        cout << "Somme: " << somme << endl;
        //        cout << endl;
        return sortie;
}

double CritereConvergenceLQmoinsQ(int nb_vitesses, double discount_factor, map<int, vector<Job> > matrix_job, vector<vector<int> > & EspaceEtatTEST, vector<int> & VitesseGen, int max_speeds,vector<vector<int> > & espace_detat_initInt, int max_deadline, vector<int> PosEtat, vector<vector<int> > & espace_detat_bis2, vector<double> & PctEtatVisit, bool VI, vector<double> & EnergieOrdonnerProv_Specifique) {
        vector<double> VecteurCout;
        
        vector<int> VitesseMin, VitesseMax;
        vector<vector<double> >  Energie; vector<vector<int> >  nbre_passage;
        vector<vector<double> >  MinEnergie; vector<vector<double> >  VitesseEnregistrer;
        
        boost::numeric::ublas::matrix<double> Proba_transition_matrix((int)EspaceEtatTEST.size(),(int)EspaceEtatTEST.size());
        for (unsigned i = 0; i < Proba_transition_matrix.size1 (); ++ i)
                for (unsigned j = 0; j < Proba_transition_matrix.size2 (); ++ j)
                        Proba_transition_matrix (i, j) = 0;
        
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
        
        // @DONE CONSTRUCTION DE LA MATRICE DE CHANGEMENT DETAT
        for (int i=0; i<EspaceEtatTEST.size(); i++) {
                vector<Job> test = matrix_jobBis[0];
                for (int ij=0; ij<test.size(); ij++) {
                        int index = Calcul_etat_suivant_espace_general_BIS(i,test[ij].deadline,test[ij].taille,VitesseGen[i], EspaceEtatTEST,VitesseMin,VitesseMax,Energie,nbre_passage, max_deadline, max_speeds, MinEnergie, VitesseEnregistrer);
                        if (index >= EspaceEtatTEST.size() || i>=EspaceEtatTEST.size())
                                cout << "OUT OF BOUNDS for Pmatrix" << endl;
                        Proba_transition_matrix(i,index) += test[ij].arrival_rate;
                }
        }
        
        // Calcul de LQ-Q = max(r_d + discnt*P_d*Q) - Q
        vector<double> SetLQmoinsQ;
        for (int i=0; i<EspaceEtatTEST.size(); i++) {
                double value = cout_nrj(VitesseGen[i], max_speeds);
                vector<Job> test = matrix_jobBis[0];
                for (int ij=0; ij<test.size(); ij++) {
                        int index = Calcul_etat_suivant_espace_general_BIS(i,test[ij].deadline,test[ij].taille,VitesseGen[i],EspaceEtatTEST,VitesseMin,VitesseMax,Energie,nbre_passage, max_deadline, max_speeds, MinEnergie,VitesseEnregistrer);
                        value += discount_factor*test[ij].arrival_rate*EnergieOrdonnerProv_Specifique[index];
                }
                value -= EnergieOrdonnerProv_Specifique[i];
                cout << fabs(value) << ",";
                SetLQmoinsQ.push_back(fabs(value));
        }
        cout << endl;
        double max_SetLQmoinsQ = *max_element(SetLQmoinsQ.begin(), SetLQmoinsQ.end()) - *min_element(SetLQmoinsQ.begin(), SetLQmoinsQ.end());
        cout << "Span SetLQmoinsQ: " << max_SetLQmoinsQ << endl;
        cout << endl;
        return max_SetLQmoinsQ;
}

/*** @TODO ***/
// CalculTAuxConvergence au fur et à mesure de Qlearning ou Pmatrix
int CalculTauxConvergence(bool ApprentissagePMatrix, unordered_map<size_t,vector<double> > & EnergieSave_TableHachage,bool ApprentissagePmatrix, unordered_map<size_t,vector<int> > & VitessesTableHachage, unordered_map<size_t,int > & VitesseChoisie_TableHachage, unordered_map<size_t,vector<int> > & Etat_TableHachage, vector<vector<double> > & espace_detat_init, vector<vector<int> > & espace_detat_bis2, int max_deadline, vector<int> & vitesse_gen_gen,vector<int> & VitesseGen_MatrixProb, int nb_vitesses,  double discount_factor, map<int, vector<Job> > & matrix_job,int max_speeds, int max_deadlines,vector<vector<int> > & EspaceEtat_MatrixProba, vector<vector<double > > & SortieValueNrjParIteration) {
        vitesse_gen_gen.erase(vitesse_gen_gen.begin(), vitesse_gen_gen.end());
        vector<double>::iterator itcurrent;
        int indice_position;
        
        for (std::unordered_map<size_t, vector<int> >::iterator it = Etat_TableHachage.begin(); it != Etat_TableHachage.end(); it++) {
                itcurrent = min_element(EnergieSave_TableHachage[it->first].begin(),EnergieSave_TableHachage[it->first].end());
                indice_position = (int)(distance(EnergieSave_TableHachage[it->first].begin(),itcurrent));
                VitesseChoisie_TableHachage[it->first] = calcul_OA_espace_compact(Etat_TableHachage[it->first]) + indice_position;
        }
        unordered_map<size_t, vector<double> >::iterator it1 = EnergieSave_TableHachage.begin();
        unordered_map<size_t, vector<int> >::iterator it2 = VitessesTableHachage.begin();
        for (std::unordered_map<size_t, vector<int> >::iterator it = Etat_TableHachage.begin(); it != Etat_TableHachage.end(); it++) {
                vector<double>::iterator itt = min_element(EnergieSave_TableHachage[it->first].begin(), EnergieSave_TableHachage[it->first].end());
                int dist = (int)distance(EnergieSave_TableHachage[it->first].begin(), itt);
                VitesseChoisie_TableHachage[it->first] = VitessesTableHachage[it->first][dist];
                it1++;it2++;
        }
        //=====
        
        vector<vector<vector<int> > > VitesseEtatCompact;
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
        vector<double> EnergieQmatriceOptimale;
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
                //@TODO
                double value = *min_element(EnergieSave_TableHachage[itetat->first].begin(), EnergieSave_TableHachage[itetat->first].end());
                EnergieQmatriceOptimale.push_back(value);
        }
        
        //                cout << "================================================ CAS LEARNING ESPACE COMPLET ================================================" << endl;
        vector<vector<double> > Energie_BIS;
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
        
        bool VI = false;
        
        vector<double> EnergieOrdonnerProv_Specifique,EnergieOrdonnerProv_SpecifiqueQl2;
        
        if (espace_detat_bis2.size() != EspaceEtat_MatrixProba.size()) {
                cout << "tous les etats n'ont pas été visités par matriceProba: " << EspaceEtat_MatrixProba.size() << " < " << espace_detat_bis2.size() << endl;
        }
        vector<double> PctEtatVisit;
        vector<double> cas_MatrixProba;
        vector<double> EnergieOAQl2Ql3VI,Etat1_EnergieOAQl2Ql3VI;
        vector<double> nrjOA,nrjQl2,nrjQl3,nrjVI;
        
        vector<double> Energie_Etat1_PAppriseQl;
        
        /*** Rajout de la comparaison du cout de la politique de MatrixProba avec l'apprentissage de la matrice de Proba ***/
        if (ApprentissagePMatrix) {
                EspaceEtatTEST = EspaceEtat_MatrixProba;
                VitesseGen = VitesseGen_MatrixProb;
                PctEtatVisit = Pct_Etat_visiter(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, EspaceEtatTEST,  max_deadline,  PosEtat_MatrixProba);
                cas_MatrixProba = CalculEnergieParEtat(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, EspaceEtatTEST,  max_deadline,  PosEtat_MatrixProba,EspaceEtatTEST,PctEtatVisit,VI,EnergieOrdonnerProv_Specifique);
                cout << "CAS MATRIX APPRENTISSAGE PROBA, cout en letat (0,0): " << cas_MatrixProba[1] << endl;
                Energie_Etat1_PAppriseQl.push_back(cas_MatrixProba[0]);Energie_Etat1_PAppriseQl.push_back(cas_MatrixProba[1]);
        }
        if (!ApprentissagePMatrix) {
                EspaceEtatTEST =  espace_detat_bis2; // espace_detat_initInt; espace_detat_bis2
                VitesseGen = vitesse_gen_gen; //sortie_VI[1][0]; // VitessesChoisiesOA; vitesse_gen_gen
                PctEtatVisit = Pct_Etat_visiter(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, EspaceEtatTEST,  max_deadline,  PosEtat);
                nrjQl3 = CalculEnergieParEtat(nb_vitesses,  discount_factor,  matrix_job,  EspaceEtatTEST,  VitesseGen,  max_speeds, espace_detat_initInt,  max_deadline,  PosEtat,espace_detat_bis2,PctEtatVisit,VI,EnergieOrdonnerProv_Specifique);
                cout << "Value Nrj: " << nrjQl3 << endl;
                Energie_Etat1_PAppriseQl.push_back(nrjQl3[0]);Energie_Etat1_PAppriseQl.push_back(nrjQl3[1]);
                // TODO critère de convergence LQ - Q
                double maxQLmoinsL;
                maxQLmoinsL = CritereConvergenceLQmoinsQ( nb_vitesses, discount_factor, matrix_job, EspaceEtatTEST, VitesseGen, max_speeds,espace_detat_initInt, max_deadline, PosEtat, espace_detat_bis2, PctEtatVisit, VI, EnergieQmatriceOptimale);
                Energie_Etat1_PAppriseQl.push_back(fabs(maxQLmoinsL));
        }
        SortieValueNrjParIteration.push_back(Energie_Etat1_PAppriseQl);
        return 0;
}

// @TODO Qlearning sur l'ensemble des états
// Pour tous les états
//int QLearning_espace_compact_multiEtatsVisiter(vector<double> & EcartAvecOptimal, double valueVI0, int nb_vitesses, mt19937 generator,uniform_real_distribution<double> dis, double discount_factor,int max_deadline,int max_size,int max_period, map<int, vector<Job> > matrix_job, int nb_simulation_apprentissage, vector<int> EnsembleVitesses, unordered_map<size_t,int> & VitesseChoisie_TableHachage, unordered_map<size_t,vector<int> > & Etat_TableHachage, unordered_map<size_t,int> & NbrePassage_TableHachage,unordered_map<size_t,vector<double> > & Energie_TableHachage_Specifique, bool test_Specifique) {
int QLearning_espace_compact_multiEtatsVisiter(vector<vector<int> > & EspaceEtat_MatrixProba,vector<int> & vitesse_gen_gen,vector<int> & VitesseGen_MatrixProb,vector<vector<double> > & espace_detat_init,vector<vector<int> > & espace_detat_bis2,vector<double> & EcartAvecOptimal,double valueVI0,int nb_vitesses,mt19937 generator,uniform_real_distribution<double> dis,double discount_factor,int max_deadline,int max_size,int max_period,map<int, vector<Job> > matrix_job,int nb_simulation_apprentissage, vector<int> EnsembleVitesses,unordered_map<size_t,int> & VitesseChoisie_TableHachage,unordered_map<size_t,vector<int> > & Etat_TableHachage, unordered_map<size_t,int> & NbrePassage_TableHachage,unordered_map<size_t,vector<double> > & Energie_TableHachage_Specifique,bool test_Specifique, vector<vector<double> > & SortieValueNrjParIteration, vector<vector<double> > & ConvergenceRate) {
        //int QLearning_espace_compact_multiEtatsVisiter(vector<vector<int> > & EspaceEtat_MatrixProba,vector<int> & vitesse_gen_gen, vector<int> & VitesseGen_MatrixProb, vector<vector<double> > & espace_detat_init,vector<vector<int> > & espace_detat_bis2, vector<double> & EcartAvecOptimal, double valueVI0, int nb_vitesses, mt19937 generator,uniform_real_distribution<double> dis, double discount_factor,int max_deadline,int max_size,int max_period, map<int, vector<Job> > matrix_job, int nb_simulation_apprentissage, vector<int> EnsembleVitesses, unordered_map<size_t,int> & VitesseChoisie_TableHachage, unordered_map<size_t,vector<int> > & Etat_TableHachage, unordered_map<size_t,int> & NbrePassage_TableHachage,unordered_map<size_t,vector<double> > & Energie_TableHachage_Specifique, bool test_Specifique) {
        map<int, vector<int> > ETaches_courant;
        //        double average_value_Rleanring = 0; //@TODO cas R_learning
        //        bool affiche = false;
        
        int max_vitesse = 20; // size_t special type for key in hash function
        //        unordered_map<size_t,vector<int> > EspaceDetat_TableHachage;
        unordered_map<size_t,vector<double> > Energie_TableHachage;
        unordered_map<size_t,vector<int> > Vitesses_TableHachage,VitessesSave_TableHachage; //, Etat_TableHachage;
        //unordered_map<size_t,int> NbrePassage_TableHachage;//, VitesseChoisie_TableHachage;
        
        unordered_map<size_t, vector<double> > EnergieSave_TableHachage; vector<double> EnergieSave; EnergieSave.push_back(0);
        //        unordered_map<size_t, vector<int> > VitessesChoisie_TableHachage; vector<int> VitesseChoisie; VitesseChoisie.push_back(0);
        
        double energie_OA_tot = 0, energie_Qlearning_tot = 0, learning_factor;
        
        vector<vector<int> > job_arrive; int ct,dt;
        
        vector<int> etat_courant(2,0), etat_courant_OA(2,0), etat_suivant_OA, deadline_res, taille_res;
        int vitesse_considere = 0;
        //        vitesse_apprise_OA = 0;
        std::unordered_map<size_t,vector<double> >::const_iterator it;
        
        // Choix sur le type de clé
        size_t hash_etat_courant = boost::hash_value(etat_courant), hash_etat_suivant;
        size_t positionEtat0 = hash_etat_courant;
        
        vector<double> Energie_intProv; Energie_intProv.push_back(cout_nrj_learning(vitesse_considere, vitesse_considere, vitesse_considere));
        Energie_TableHachage[hash_etat_courant] = Energie_intProv;
        vector<int> Vitesses_intProv; Vitesses_intProv.push_back(vitesse_considere);
        Vitesses_TableHachage[hash_etat_courant] = Vitesses_intProv;
        NbrePassage_TableHachage[hash_etat_courant] = 1;
        Etat_TableHachage[hash_etat_courant] = etat_courant;
        
        int i=0, indice_position,vitesse_OA;//indice_position_suiv,vitesse_apprise
        
        vector<double> ComparaisonEnergieTotOAQlearning;
        vector<double>::iterator itcurrent;
        
        std::unordered_map<size_t, vector<int> > ReservedMap;
        std::unordered_map<size_t,vector<double> >::const_iterator it_hash;
        vector<double> ConvergenceRateEvolution;
        
        vector<unordered_map<size_t, vector<double> > > Moyenne_Energie;
        
        while(i<nb_simulation_apprentissage) {// && (abs(energie_Qlearning_tot - energiePrec_Qlearning_tot) > 0.000001 || abs(energie_OA_tot - energiePrec_OA_tot) > 0.000001)) {
                
                //                if (i>10000 && abs((valueVI0 - Energie_TableHachage[positionEtat0][0])/Energie_TableHachage[positionEtat0][0]) < 0.05)s
                //                        break;
                if ((i==10000 || i==100000 || i==1000000 || i==5000000 || i==10000000) && nb_vitesses>2) {
                        cout << "::===> Nombre d'Iteration: " << i << endl;
                        cout << "Ecart en %: " << abs((valueVI0 - Energie_TableHachage[positionEtat0][0])/Energie_TableHachage[positionEtat0][0]) << " et en absolu: " << abs(valueVI0 - Energie_TableHachage[positionEtat0][0]) << endl;
                        cout << "Q(0,0)= " << Energie_TableHachage[positionEtat0][0] << " vs valueVI (0) " << valueVI0 << endl;
                        EcartAvecOptimal.push_back(abs((valueVI0 - Energie_TableHachage[positionEtat0][0])/Energie_TableHachage[positionEtat0][0]));
                        EcartAvecOptimal.push_back(abs((valueVI0 - Energie_TableHachage[positionEtat0][0])));
                        ConvergenceRateEvolution.push_back(abs((valueVI0 - Energie_TableHachage[positionEtat0][0])/Energie_TableHachage[positionEtat0][0]));
                        
                        CalculTauxConvergence(false,EnergieSave_TableHachage, true, Vitesses_TableHachage,VitesseChoisie_TableHachage, Etat_TableHachage, espace_detat_init, espace_detat_bis2, max_deadline, vitesse_gen_gen, VitesseGen_MatrixProb, nb_vitesses, discount_factor, matrix_job, max_vitesse, max_deadline,EspaceEtat_MatrixProba,SortieValueNrjParIteration);
                }
                //                // @TODO Critère d'arret LQ-Q
                //                if (i>10000 ){// && CalculLvalue(Energie_TableHachage, Vitesses_TableHachage)- Energie_TableHachage[positionEtat0][0] < 0.05) {
                //                        cout << "Convergence du Puterman" << endl;
                //                }
                unordered_map<size_t,vector<int> > EtatProv;
                unordered_map<size_t,vector<double> > Energie_TableHachageProv;
                unordered_map<size_t,vector<int> > Vitesses_TableHachageProv;
                /** Création du job arrivée    **/
                job_arrive = simulation_job_generale_mersennetwister(generator,dis, matrix_job, max_size, max_deadline,max_period,1);
                ct=job_arrive[0][0]; dt=job_arrive[1][0]; //deadline_res.push_back(dt);taille_res.push_back(ct);
                
                // @ADD Parcout l'ensemble des états
                EnergieSave_TableHachage.erase(EnergieSave_TableHachage.begin(), EnergieSave_TableHachage.end());
                EnergieSave_TableHachage = Energie_TableHachage;
                VitessesSave_TableHachage.erase(VitessesSave_TableHachage.begin(), VitessesSave_TableHachage.end());
                VitessesSave_TableHachage = Vitesses_TableHachage;
                
                for (std::unordered_map<size_t, vector<int> >::iterator it = Etat_TableHachage.begin(); it != Etat_TableHachage.end(); it++) {
                        etat_courant = it->second;
                        hash_etat_courant = boost::hash_value(etat_courant);
                        
                        for (int ispeed=0;ispeed<Vitesses_TableHachage[it->first].size(); ispeed++) {
                                vector<int> etat_suivant;
                                vector<int> res = etat_courant;
                                
                                Changement_Etat_Espace_Compact(etat_courant,etat_suivant,Vitesses_TableHachage[it->first][ispeed],ct,dt);
                                
                                // Si present recupere son hash, sinon rajout dand la map
                                hash_etat_suivant = boost::hash_value(etat_suivant);
                                it_hash = Energie_TableHachage.find(hash_etat_suivant);
                                
                                if (it_hash==Energie_TableHachage.end()) {
                                        // @TODO A rajouter dans letat provisoire
                                        // @TODO Rajout pour chaque parametre
                                        vector<double> Energie_int; vector<int> Vitesses_int;
                                        vitesse_OA = calcul_OA_espace_compact(etat_suivant);
                                        double max_w = 0;
                                        for (int max_wk=0; max_wk<etat_suivant.size(); max_wk++) {
                                                max_w += etat_suivant[max_wk];
                                                max_wk++;
                                        }
                                        
                                        /*** CAS OA-1 ***/
                                        double firstStep = 0;
                                        for (int max_wk=0; max_wk<etat_suivant.size(); max_wk++) {
                                                if(etat_suivant[max_wk+1]==1)
                                                        firstStep += etat_suivant[max_wk];
                                                max_wk++;
                                        }
                                        //                                        cout << firstStep << "  <  " << etat_suivant;
                                        if (vitesse_OA-1 >= 0 && vitesse_OA-1 >= firstStep) {
                                                Vitesses_int.push_back(vitesse_OA-1);
                                                Energie_int.push_back(cout_nrj(vitesse_OA-1,max_vitesse) + cout_nrj(3,max_vitesse)*discount_factor/(1-discount_factor));
                                        }
                                        
                                        Vitesses_int.push_back(vitesse_OA);
                                        Energie_int.push_back(cout_nrj(vitesse_OA,max_vitesse) + cout_nrj(3,max_vitesse)*discount_factor/(1-discount_factor)); // +cout_nrj(8,max_vitesse)*discount_factor/(1-discount_factor)
                                        
                                        if (nb_vitesses == 3 && vitesse_OA+1 <= max_w) {
                                                Vitesses_int.push_back(vitesse_OA+1);
                                                Energie_int.push_back(cout_nrj(vitesse_OA+1,max_vitesse) + cout_nrj(3,max_vitesse)*discount_factor/(1-discount_factor)); // +cout_nrj(8,max_vitesse)*discount_factor/(1-discount_factor)
                                        }
                                        /*****/
                                        Energie_TableHachageProv[hash_etat_suivant] = Energie_int;
                                        Vitesses_TableHachageProv[hash_etat_suivant] = Vitesses_int;
                                        NbrePassage_TableHachage[hash_etat_suivant] = 1;
                                        EtatProv[hash_etat_suivant] = etat_suivant;
                                        VitesseChoisie_TableHachage[hash_etat_suivant] = Vitesses_int[0];
                                        indice_position = 0;
                                        
                                        learning_factor = 1/(double)(pow((double)(NbrePassage_TableHachage[hash_etat_courant]),0.85));
                                        
                                        itcurrent = min_element(Energie_TableHachageProv[hash_etat_suivant].begin(),Energie_TableHachageProv[hash_etat_suivant].end());
                                        indice_position = (int)(distance(Energie_TableHachageProv[hash_etat_suivant].begin(),itcurrent));
                                        
                                        Energie_TableHachage[hash_etat_courant][ispeed] = (1-learning_factor) * EnergieSave_TableHachage[hash_etat_courant][ispeed] + learning_factor * (cout_nrj_learning((double)VitessesSave_TableHachage[hash_etat_courant][ispeed],max_vitesse,0) + discount_factor * Energie_TableHachageProv[hash_etat_suivant][indice_position]);
                                } else {
                                        // @DONE Recherche du min avec calcul de lenergie minimale (calcul de la position)
                                        itcurrent = min_element(EnergieSave_TableHachage[hash_etat_suivant].begin(),EnergieSave_TableHachage[hash_etat_suivant].end());
                                        indice_position = (int)(distance(EnergieSave_TableHachage[hash_etat_suivant].begin(),itcurrent));
                                        NbrePassage_TableHachage[hash_etat_suivant]+=1;
                                        
                                        learning_factor = 1/(double)(pow((double)(NbrePassage_TableHachage[hash_etat_courant]),0.85));
                                        //                                        learning_factor = 1/(double)(pow((double)i+1,0.85));
                                        Energie_TableHachage[hash_etat_courant][ispeed] = (1-learning_factor) * EnergieSave_TableHachage[hash_etat_courant][ispeed] + learning_factor * (cout_nrj_learning((double)VitessesSave_TableHachage[hash_etat_courant][ispeed],max_vitesse,0) + discount_factor * EnergieSave_TableHachage[hash_etat_suivant][indice_position]);
                                }
                        }
                }
                unordered_map<size_t, vector<double> >::iterator it1 = Energie_TableHachageProv.begin();
                unordered_map<size_t, vector<int> >::iterator it2 = Vitesses_TableHachageProv.begin();
                unordered_map<size_t, int >::iterator it3 = NbrePassage_TableHachage.begin();
                for (std::unordered_map<size_t, vector<int> >::iterator it = EtatProv.begin(); it != EtatProv.end(); it++) {
                        Etat_TableHachage[it->first] = it->second;
                        Energie_TableHachage[it1->first] = it1->second;
                        Vitesses_TableHachage[it2->first] = it2->second;
                        NbrePassage_TableHachage[it3->first] = it3->second;
                        it1++;it2++;it3++;
                }
                i++;
        }
        /*** MOYENNISATION ***/
        if (nb_vitesses==3 && false) { // mettre à true si on veut que la dernière valeure soit prise en compte
                cout << "::===> Nombre d'Iteration: " << i << endl;
                cout << "Ecart en %: " << abs((valueVI0 - Energie_TableHachage[positionEtat0][0])/Energie_TableHachage[positionEtat0][0]) << " et en absolu: " << abs(valueVI0 - Energie_TableHachage[positionEtat0][0]) << endl;
                cout << "Q(0,0)= " << Energie_TableHachage[positionEtat0][0] << " vs valueVI (0) " << valueVI0 << endl;
                EcartAvecOptimal.push_back(abs((valueVI0 - Energie_TableHachage[positionEtat0][0])/Energie_TableHachage[positionEtat0][0]));
                EcartAvecOptimal.push_back(abs((valueVI0 - Energie_TableHachage[positionEtat0][0])));
                ConvergenceRateEvolution.push_back(abs((valueVI0 - Energie_TableHachage[positionEtat0][0])/Energie_TableHachage[positionEtat0][0]));
                ConvergenceRate.push_back(ConvergenceRateEvolution);
        }
        
        for (std::unordered_map<size_t, vector<double> >::iterator it = EnergieSave_TableHachage.begin(); it != EnergieSave_TableHachage.end(); it++) {
                EnergieSave_TableHachage[it->first] = EnergieSave_TableHachage[it->first];
                
        }
        Energie_TableHachage_Specifique = Energie_TableHachage;
        
        for (std::unordered_map<size_t, vector<int> >::iterator it = Etat_TableHachage.begin(); it != Etat_TableHachage.end(); it++) {
                itcurrent = min_element(EnergieSave_TableHachage[it->first].begin(),EnergieSave_TableHachage[it->first].end());
                indice_position = (int)(distance(EnergieSave_TableHachage[it->first].begin(),itcurrent));
                VitesseChoisie_TableHachage[it->first] = calcul_OA_espace_compact(Etat_TableHachage[it->first]) + indice_position;
        }
        unordered_map<size_t, vector<double> >::iterator it1 = Energie_TableHachage.begin();
        unordered_map<size_t, vector<int> >::iterator it2 = Vitesses_TableHachage.begin();
        unordered_map<size_t, int >::iterator it3 = NbrePassage_TableHachage.begin();
        for (std::unordered_map<size_t, vector<int> >::iterator it = Etat_TableHachage.begin(); it != Etat_TableHachage.end(); it++) {
                vector<double>::iterator itt = min_element(Energie_TableHachage[it1->first].begin(), Energie_TableHachage[it1->first].end());
                int dist = (int)distance(Energie_TableHachage[it->first].begin(), itt);
                VitesseChoisie_TableHachage[it->first] = Vitesses_TableHachage[it->first][dist];
                it1++;it2++;it3++;
        }
        it1 = Energie_TableHachage.begin(); it2 = Vitesses_TableHachage.begin();it3 = NbrePassage_TableHachage.begin();
        
        i=0;
        vector<int> etat_suivant;
        etat_courant.erase(etat_courant.begin(),etat_courant.end());
        etat_courant.push_back(0); etat_courant.push_back(0);
        
        etat_courant_OA.push_back(0); etat_courant_OA.push_back(0);
        vitesse_OA=0;
        energie_OA_tot=0; energie_Qlearning_tot=0;
        return 0;
}

int Apprentissage_Matrice_Transition_general(mt19937 generator,uniform_real_distribution<double> dis, double gamma,int max_deadline, int max_size, int max_period,  map<int,vector<Job> > & matrix_job, vector<vector<int> > & Espace_detat_reduit_appris, vector<vector<double> > & Matrice_transition, int max_vitesse, vector<int> & vitesse_gen, int nb_simulation_apprentissage, vector<int> & Etatvisiter, vector<vector<vector<double > > > & sortie_VI, vector<vector<double>> & Energie_BIS) {
        // @TODO apprentissage de la forme (s1,s2,s3,s4,s5)
        map<int, vector<int> > ETaches_courant;
        //        double average_value_Rleanring = 0; //@TODO cas R_learning
        double epsilon;
        int indice_etat_courant_reduit = 0, indice_etat_suivant_reduit = 0;
        vector<int> etatprecOA,etatsuivOA;
        
        vector<vector<double> > Energie,vitesse_choisie; vector<int> VitesseMin, VitesseMax; // Pour chaque état fixe la vitesse min et la vitesse Max
        
        InitialiseQ_Matrice_dapprentissage(max_vitesse,Espace_detat_reduit_appris,VitesseMin,VitesseMax,Energie,Matrice_transition,max_deadline);
        
        // PARTIE CONSTRUCTION DE LESPACE DETAT
        vector<vector<int>> Espace_detat_reduit_appris_BIS,nbre_passage_BIS;
        vector<int> VitesseMin_BIS, VitesseMax_BIS;
        InitialiseQ_Matrice_dapprentissage_BIS(max_vitesse,Espace_detat_reduit_appris_BIS,VitesseMin_BIS,VitesseMax_BIS,Energie_BIS,nbre_passage_BIS,max_deadline);
        vector<vector<double>> Energie_res_BIS = Energie_BIS, Energie_res2_BIS = Energie_BIS; nbre_passage_BIS[0][0]++;
        
        vector<vector<double> > Energie2; Energie2=Energie;
        
        vector<vector<double>> VitesseEnregistrer = Energie;
        for (int i=0; i<VitesseEnregistrer.size(); i++) {
                for (int j=0; j<VitesseEnregistrer[i].size(); j++) {
                        VitesseEnregistrer[i][j]=0.1;
                }
        }
        
        int vitesse_apprise=0; vector<vector<int> >::iterator it; vector<vector<double> > Energie_res=Energie;vector<vector<double> > Energie_res2=Energie; double alpha; vector<int> Etat_courant_reduit; vector<int> nbre_passage(10,0); int i=0; vector<double> vitesse_res, deadline_res, taille_res;
        vector<vector<double>> MinEnergie,etat496; // vector<vector<double>> nbre_passage_par_etat = Energie;
        vector<double> MinEnergieAdd; MinEnergieAdd.push_back(0);
        MinEnergie.push_back(MinEnergieAdd);
        
        indice_etat_courant_reduit = 0; vitesse_apprise = 0;
        // CHOIX du MODE d'apprentissage
        bool cas_prti_prta = false, cas_i_a_min =true, cas_epsilon_random=false, cas_Qlearning_Sutton=false, cas_SARSA=false, cas_dble_Qlearning= false;
        bool cas_Qlearning_Sutton_Par_construction=true, cas_Speedy_Qlearning=false, cas_Speedy_Qlearning_Par_Construction=true, cas_ZAP_Qlearning=false;
        bool cas_Qlearning_lambda_Par_Construction=false, afficheEtat496=false;
        
        bool Construction_espace = true;
        //cout << matrix_job[0][i].taille << endl;
        
        vector<vector<double> > etat37;
        //        bool store_etat37=false;
        
        vector<vector<double>> Trace = Energie_BIS;
        vector<int> vitesse_choisie_BIS;
        
        nb_simulation_apprentissage = nb_simulation_apprentissage;
        double precision = 0.1;
        // @TODO A AJOUTER CRITERE DARRET: diff_Qlearning(Energie,Energie_res, nbre_passage) ||
        
        //        Online_Model_Based_Learning(generator,dis,gamma, max_deadline,  max_size,  max_period,  matrix_job, Espace_detat_reduit_appris, Matrice_transition, max_vitesse, vitesse_gen, nb_simulation_apprentissage, Etatvisiter, sortie_VI);
        
        vector<vector<double> > Energie_prec = Energie_BIS;
        int ancien_nbre_etat=1;
        vector<double> Diff_value;
        double sommeLearningEnergie = 0;
        
        double energie_OA_tot=0, energie_Qlearning_tot= 0;
        vector<double> ComparaisonEnergieTotOAQlearning;
        
        for (int i=0; i<max_deadline; i++) {
                etatprecOA.push_back(0);etatsuivOA.push_back(0);
        }
        
        // CAS CONSTRUCTION DE LESPACE DETAT EN COURS
        if (Construction_espace) {
                while(i<nb_simulation_apprentissage){//!comparaison_BIS(Energie_BIS, sortie_VI, VitesseMin_BIS,Espace_detat_reduit_appris, Espace_detat_reduit_appris_BIS) ) {
                        if (cas_Qlearning_Sutton_Par_construction) {
                                epsilon=0.2;
                                //                                epsilon = 1/(double)pow(i+1,3/2);
                                Energie_prec = Energie_BIS;
                                ancien_nbre_etat=(int)(Espace_detat_reduit_appris_BIS.size());
                                
                                Qlearning_Sutton_Par_Construction( generator, dis, gamma, indice_etat_courant_reduit, indice_etat_suivant_reduit,etatprecOA, etatsuivOA,Energie_BIS, Energie_res_BIS,vitesse_apprise,VitesseEnregistrer, VitesseMin_BIS, VitesseMax_BIS, i,  Espace_detat_reduit_appris_BIS, deadline_res, taille_res, matrix_job,  max_size,  max_deadline, max_period, alpha,  max_vitesse, nbre_passage_BIS,  vitesse_choisie_BIS,  MinEnergie, afficheEtat496,  etat496, epsilon, sommeLearningEnergie, energie_OA_tot, energie_Qlearning_tot);
                                
                                if ((energie_OA_tot - energie_Qlearning_tot)/energie_Qlearning_tot < 100)
                                        ComparaisonEnergieTotOAQlearning.push_back(100*(energie_OA_tot - energie_Qlearning_tot)/energie_Qlearning_tot);
                                
                                
                                if (diff_Qlearning_Appris(Energie_BIS,Energie_prec, nbre_passage, precision)) {
                                        //                                                Affiche(Energie_BIS-Energie_prec);
                                        //                                                cout << span(Energie_BIS-Energie_prec) << endl;
                                        //                                        cout << "Ca converge ! en " << i << " itérations" << endl;
                                        //break;
                                }
                                // @TODO MinEnergieEvolution
                                for (int i=0; i<Energie_BIS.size(); i++) {
                                        if (Energie_BIS[i].size()>1) {
                                                if (Energie_BIS[0]>= Energie_BIS[1]) {
                                                        MinEnergie[i].push_back(Energie_BIS[i][1]);
                                                } else {
                                                        MinEnergie[i].push_back(Energie_BIS[i][0]);
                                                }
                                        } else {
                                                MinEnergie[i].push_back(Energie_BIS[i][0]);
                                        }
                                        VitesseEnregistrer[i].push_back(vitesse_choisie_BIS[i]);
                                }
                                
                                //                                cout << endl;
                        } else if (cas_Speedy_Qlearning_Par_Construction) {
                                if (i%100000==0)
                                        cout << "=====> " << i << endl;
                                Speedy_Qlearning_Par_Construction(Energie2,generator,dis,gamma, indice_etat_courant_reduit, indice_etat_suivant_reduit, Energie_BIS, Energie_res_BIS,Energie_res2_BIS, vitesse_apprise, VitesseEnregistrer, VitesseMin_BIS, VitesseMax_BIS, i, Espace_detat_reduit_appris_BIS, deadline_res, taille_res, matrix_job,  max_size,  max_deadline, max_period,alpha,  max_vitesse, nbre_passage_BIS, vitesse_choisie,  MinEnergie, afficheEtat496, etat496);
                        } else if (cas_Qlearning_lambda_Par_Construction) {
                                epsilon=0.2;
                                alpha=0.9;
                                if (i%100000==0) {
                                        cout << "===> entreeQl_lambda: " << i << endl; cout << Energie_BIS << endl;
                                }
                                Qlearning_lambda_Sutton_Par_Construction( generator, dis, gamma, indice_etat_courant_reduit, indice_etat_suivant_reduit,Energie_BIS, Trace,vitesse_apprise,VitesseEnregistrer, VitesseMin_BIS, VitesseMax_BIS, i,  Espace_detat_reduit_appris_BIS, deadline_res, taille_res, matrix_job,  max_size,  max_deadline, max_period, alpha,  max_vitesse, nbre_passage_BIS,  vitesse_choisie,  MinEnergie, afficheEtat496,  etat496, epsilon);
                        }
                        i++;
                        if (i%10000000==0)
                                cout << "Nbre Iteration: " << i << " <= " << nb_simulation_apprentissage << endl;
                }
                Espace_detat_reduit_appris=Espace_detat_reduit_appris_BIS;
                for (int i=0; i<Energie_BIS.size(); i++) {
                        for (int j=0; j<Energie_BIS[i].size(); j++) {
                                double diff = Energie_BIS[i][j]-Energie_prec[i][j];
                                Diff_value.push_back(diff);
                                if (diff>precision)
                                        cout << "Diff Energie_prec - Energie_suiv : " << diff << endl;
                        }
                }
                
                
        } else {
                // CAS ESPACE DETAT DEJA CONSTRUIT
                while ( i<nb_simulation_apprentissage ){//&& !comparaison(Energie,sortie_VI,VitesseMin)) {
                        if (i%100000==0)
                                cout << "=========== PASSAGE " << i << endl;
                        if (cas_prti_prta) {
                                /*** CAS VERSION ON UTILISE TOUTES LES VITESSES pour tout i et pour tout a ***/
                                MinQ_prti_prta_Qlearning(generator,dis,gamma,indice_etat_courant_reduit,indice_etat_suivant_reduit, Energie,Energie_res,  vitesse_apprise, VitesseEnregistrer,VitesseMin, VitesseMax, i, Espace_detat_reduit_appris, deadline_res, taille_res, matrix_job, max_size, max_deadline,max_period, alpha, max_vitesse,Matrice_transition,vitesse_choisie, MinEnergie,afficheEtat496,etat496);
                        } else if (cas_i_a_min) {
                                /*** VERSION OU ON CHOISIT LA VITESSE SELON LE MIN(Q) à CHAQUE PAS         ***/
                                MinQ_Qlearning(generator,dis,gamma,indice_etat_courant_reduit,indice_etat_suivant_reduit, Energie,Energie_res,  vitesse_apprise, VitesseEnregistrer,VitesseMin, VitesseMax, i, Espace_detat_reduit_appris, deadline_res, taille_res, matrix_job, max_size, max_deadline,max_period, alpha, max_vitesse,Matrice_transition,vitesse_choisie, MinEnergie,afficheEtat496,etat496);
                        } else if (cas_epsilon_random) {
                                epsilon=0.2;
                                /*** CAS VITESSES RANDOM \epsilon partie du temps                          ***/
                                MinQwithepsilon_Qlearning(generator,dis,gamma,epsilon,indice_etat_courant_reduit,indice_etat_suivant_reduit, Energie,Energie_res,  vitesse_apprise, VitesseEnregistrer,VitesseMin, VitesseMax, i, Espace_detat_reduit_appris, deadline_res, taille_res, matrix_job, max_size, max_deadline,max_period, alpha, max_vitesse,Matrice_transition,vitesse_choisie, MinEnergie,afficheEtat496,etat496);
                        } else if (cas_Qlearning_Sutton) {
                                epsilon=0.2;
                                Qlearning_Sutton( generator, dis, gamma, indice_etat_courant_reduit, indice_etat_suivant_reduit,Energie, Energie_res,vitesse_apprise,VitesseEnregistrer, VitesseMin, VitesseMax, i,  Espace_detat_reduit_appris, deadline_res, taille_res, matrix_job,  max_size,  max_deadline, max_period, alpha,  max_vitesse, Matrice_transition,  vitesse_choisie,  MinEnergie, afficheEtat496,  etat496, epsilon);
                        } else if (cas_SARSA) {
                                epsilon=9/(double)(pow((double)(i+1),(double)2/(double)3));
                                SARSA_Sutton(generator,dis,gamma,indice_etat_courant_reduit,indice_etat_suivant_reduit,Energie,Energie_res,vitesse_apprise,VitesseEnregistrer,VitesseMin,VitesseMax,i,Espace_detat_reduit_appris,deadline_res,taille_res,matrix_job,max_size,max_deadline,max_period,alpha, max_vitesse,Matrice_transition,vitesse_choisie,MinEnergie,afficheEtat496, etat496,epsilon);
                        } else if (cas_dble_Qlearning) {
                                epsilon=0.2;
                                double_Qlearning_Sutton(Energie2,generator,dis,gamma, indice_etat_courant_reduit, indice_etat_suivant_reduit, Energie, Energie_res, vitesse_apprise, VitesseEnregistrer, VitesseMin, VitesseMax, i,  Espace_detat_reduit_appris,  deadline_res, taille_res, matrix_job,  max_size,  max_deadline, max_period,alpha,  max_vitesse, Matrice_transition, vitesse_choisie,  MinEnergie, afficheEtat496, etat496, epsilon);
                        } else if (cas_Speedy_Qlearning) {
                                epsilon=0.2;
                                Speedy_Qlearning_Azar(Energie2,generator,dis,gamma, indice_etat_courant_reduit, indice_etat_suivant_reduit, Energie, Energie_res,Energie_res2, vitesse_apprise, VitesseEnregistrer, VitesseMin, VitesseMax, i,  Espace_detat_reduit_appris,  deadline_res, taille_res, matrix_job,  max_size,  max_deadline, max_period,alpha,  max_vitesse, Matrice_transition, vitesse_choisie,  MinEnergie, afficheEtat496, etat496, epsilon);
                        } else if (cas_ZAP_Qlearning) {
                                epsilon=0.2;
                                ZAP_Qlearning( generator, dis, gamma, indice_etat_courant_reduit, indice_etat_suivant_reduit,Energie, Energie_res,vitesse_apprise,VitesseEnregistrer, VitesseMin, VitesseMax, i,  Espace_detat_reduit_appris, deadline_res, taille_res, matrix_job,  max_size,  max_deadline, max_period, alpha,  max_vitesse, Matrice_transition,  vitesse_choisie,  MinEnergie, afficheEtat496,  etat496, epsilon);
                        }
                        i++;
                }
        }
        
        //        cout << "Energie consommé: " << sommeLearningEnergie  << endl;
        //        cout << "etat visités" << endl;
        //        for (int i=0; i<Espace_detat_reduit_appris_BIS.size(); i++) {
        //                if ( Espace_detat_reduit_appris_BIS[i][0]==0 && Espace_detat_reduit_appris_BIS[i][1]==1 && Espace_detat_reduit_appris_BIS[i][2]==5) {
        //                        
        //                        cout << i << " =====> " << Espace_detat_reduit_appris_BIS[i] <<  " avec vitesse:  " << vitesse_choisie_BIS[i] << " nbre_passage " << nbre_passage_BIS[i] << endl;
        //                        cout << "Energie" << endl;
        //                        Affiche(Energie_BIS[i]);
        //                }
        //        }
        
        //        cout << "======================================" << endl;
        //        for (int i=0; i<Espace_detat_reduit_appris_BIS.size(); i++) {
        //                cout << i << " =====> " << Espace_detat_reduit_appris_BIS[i] <<  " avec vitesse:  " << vitesse_choisie_BIS[i] << " nbre_passage " << nbre_passage_BIS[i] << endl;
        //                Affiche(Energie_BIS[i]);
        //                cout << endl;
        //        }
        EnregistrerVector(ComparaisonEnergieTotOAQlearning, "OAvsQlearningGeneralLearning");
        cout << "====================================================================================" << endl;
        cout << "====== OAVSQLEARNING ESPACE COMPLET: " << ComparaisonEnergieTotOAQlearning[(int)ComparaisonEnergieTotOAQlearning.size()-1] << endl;
        cout << "====================================================================================" << endl;
        
        vitesse_gen=vitesse_choisie_BIS;
        
        bool afficheEtat37=false;
        if (afficheEtat37) {
                cout << etat37 << endl;
                Fichier_Enregistrer1etat(etat37, nb_simulation_apprentissage);
        }
        cout << "nb itération " << i << endl;
        cout << "taille de l'esapce detat: " << Espace_detat_reduit_appris_BIS.size() << endl;
        
        if (afficheEtat496)
                Fichier_EnregistrerEtat036(etat496,10);
        cout << "nbre job " << nbre_job << endl;
        /*** CALCUL VitesseMajoritaire ***/
        bool vitesseMajoritaire=false;
        if (!Construction_espace)
                Calcul_Vitesse_gen_apres_Qlearning(vitesseMajoritaire,Energie, VitesseMin, vitesse_gen, VitesseEnregistrer);
        
        //        if (false && Construction_espace) {
        //                Calcul_Vitesse_gen_apres_Qlearning(vitesseMajoritaire,Energie_BIS, VitesseMin_BIS, vitesse_gen, VitesseEnregistrer);
        //                vector<int> position_espace_VI;
        //                // Calcul du vecteur d'etat vu
        //                for (int i=0;i<Espace_detat_reduit_appris_BIS.size();i++) {
        //                        for (int j=0; j<Espace_detat_reduit_appris.size(); j++) {
        //                                if (Espace_detat_reduit_appris_BIS[i]==Espace_detat_reduit_appris[j]) {
        //                                        position_espace_VI.push_back(j);
        //                                        break;
        //                                }
        //                        }
        //                }
        //                Affichage_VIvsQl_Construction(position_espace_VI,sortie_VI,vitesse_gen,Espace_detat_reduit_appris);
        //        }
        /*** AFFICHAGE par print des résultats ***/
        bool affichage_print_result=false;
        if (affichage_print_result)
                Affiche_resultat_Qlearning(Energie,Energie_res,vitesse_gen,VitesseMin,Espace_detat_reduit_appris,nbre_passage,VitesseEnregistrer,Etatvisiter);
        
        /*** Tracage de courbes, enregistrement dans un fichier ***/
        bool affiche_fichier=true, afficheVitesse=true, afficheQ=true;
        int PasDAnalyse=1; // considère 1 point tous les PasDAnalyse pas
        if (affiche_fichier) {
                if (afficheQ)
                        Fichier_EnregistrerCourbeQ(MinEnergie,vitesse_choisie,Espace_detat_reduit_appris,nb_simulation_apprentissage,PasDAnalyse);
                if (afficheVitesse)
                        Fichier_EnregistrerCourbeVitesse(MinEnergie,VitesseEnregistrer,Espace_detat_reduit_appris,nb_simulation_apprentissage,PasDAnalyse);
        }
        //cout << endl;
        
        return 0;
}


/***************************************************************************/
/**** Apprentissage précédent / TEST   *************************************/
/** 1) Simulation des jobs sur i itérations                               **/
/** 2) Qlearning Apprentissage des vitesses et des Etats                  **/
/** 3) Verifie que l'on a bien visité suffisament les etats               **/
/***************************************************************************/
int Apprentissage_Matrice_Transition(int NbreIterations, int nbre_taches, int max_deadline, int max_size, int max_period,  map<int,vector<Job> > & matrix_job, vector<vector<int> > & Espace_detat_reduit_appris, vector<vector<double> > & Matrice_transition, int max_vitesse, vector<int> & vitesse_gen) {
        map<int, vector<int> > ETaches_courant;
        double average_value_Rleanring = 0; vector<int> Etat_courant_reduit; int indice_etat_courant_reduit = 0; int indice_etat_suivant_reduit = 0; vector<vector<double> > Energie;
        // Pour chaque état fixe la vitesse min et la vitesse Max
        vector<int> VitesseMin,VitesseMax,NewTache; NewTache.push_back(0); NewTache.push_back(0); // pour la fonction recherche etat suivant car on a pas de tache simulé
        vector<vector<int> > job_arrive; int ct,dt;
        /*** INITIALISATION: Etat (0,...,0) ***/
        vector<int> ajout_vect;
        for (int j=0; j<nbre_taches*2+1; j++)
                ajout_vect.push_back(0);
        Espace_detat_reduit_appris.push_back(ajout_vect);
        indice_etat_suivant_reduit = (int)(Espace_detat_reduit_appris.size())-1;
        Ajout_vitesse_et_Energie(VitesseMin, VitesseMax, Energie,Matrice_transition, indice_etat_suivant_reduit, 0, Espace_detat_reduit_appris, max_deadline);
        /** initialisation de la vitesse du pas prec à nulle **/
        int vitesse_apprise=0; vector<double> test2; test2.push_back(0); vector<vector<int> >::iterator it;int sortie_value; vector<vector<double> > Energie_res; int k=0;int i=1; double alpha=0; vector<int> nbre_passage(100,0);
        //         bool affiche =false; //@TODO CAS ou l'on veut afficher les resultats deans le terminal
        //        while (diff_Qlearning(Energie,Energie_res)) {
        //        while(diff_Qlearning(Energie,Energie_res, nbre_passage)) {
        while (i<NbreIterations) {
                indice_etat_courant_reduit =indice_etat_suivant_reduit;
                //                // Arrivé de la nouvelle tache (ct,dt)
                //                if (affiche) {
                //                        cout << "calcul job arrive" << endl;
                //                        for (map<int,vector<Job> >::iterator it = matrix_job.begin(); it != matrix_job.end(); it++) {
                //                                cout << it->first << "  " << (it->second)[0].deadline <<  "  " << (it->second)[0].arrival_rate << endl;
                //                        }
                //                }
                
                job_arrive = simulation_job_generale(matrix_job, max_size, max_deadline,max_period,1);
                ct=job_arrive[0][0]; dt=job_arrive[1][0];
                
                // @DONE W_t+1 = Actualise(W_t, J_t, v_t)
                //indice_etat_suivant_reduit = recherche_etat_suiv_restreint_ktaches_bis(indice_etat_courant_reduit, dt, ct, NewTache, vitesse_apprise, Espace_detat_reduit_appris, Etat_courant_reduit);
                //                if (affiche) {
                //                        cout << "======" << endl;
                //                        cout << "tache: " << ct << "  " << dt << endl;
                //                        cout << "vitesse: " << vitesse_apprise << endl;
                //                        cout << "Etat courant avant " << endl;
                //                        for (map<int, vector<int> >::iterator it = ETaches_courant.begin(); it != ETaches_courant.end(); it++)
                //                                cout << it->second[0] << "  " << it->first << endl;
                //                        cout << "tache  " << ct << "  " << dt << "  " << vitesse_apprise << endl;
                //                        Construction_Etat_restreint(ETaches_courant,2,Etat_courant_reduit, NewTache);
                //                        cout << "etat prec:          " << Etat_courant_reduit;
                //                        Etat_courant_reduit.clear();
                //                }
                
                Actualise_etat_suivant(ETaches_courant,ct,dt,vitesse_apprise);
                // sortie_value = w(\Delta)
                sortie_value = Construction_Etat_restreint(ETaches_courant,2,Etat_courant_reduit, NewTache);
                Etat_courant_reduit[Etat_courant_reduit.size()-1] = sortie_value;
                it = find(Espace_detat_reduit_appris.begin(),Espace_detat_reduit_appris.end(),Etat_courant_reduit);
                // indice de l'etat dans lespace detat reduit appris
                indice_etat_suivant_reduit = (int)(it-Espace_detat_reduit_appris.begin());
                
                // @DONE Rajout de Etat_courant_reduit dans Espace_detat_reduit_appris s'il nexiste pas.
                if (indice_etat_suivant_reduit>=(int)(Espace_detat_reduit_appris.size()) ) {
                        cout << "Ajout etat " << endl;
                        Espace_detat_reduit_appris.push_back(Etat_courant_reduit); // Ajout etat
                        indice_etat_suivant_reduit = (int)(Espace_detat_reduit_appris.size())-1;
                        /*** @DONE Initialisation pour chaque etat de la vitesse minimale permise et de la vitesse maximale permise ***/
                        /*** Ajouter 0 valeur dans le veteur énergie qui correspond au nombre de vitesse v_max - v_min              ***/
                        /*** Ajout de la vitesseMin et de la vitesseMax dans le vecteur corrspondant                                ***/
                        Ajout_vitesse_et_Energie(VitesseMin, VitesseMax, Energie, Matrice_transition, indice_etat_suivant_reduit, max_vitesse, Espace_detat_reduit_appris, max_deadline);
                }
                nbre_passage[indice_etat_suivant_reduit]++;
                
                // @DONE Q-learning pour v_t => actualise Qt
                Energie_res = Energie;
                // @MODIFIER le critère darrêt
                alpha = 1/(double)(1+nbre_passage[indice_etat_courant_reduit]);
                
                // @MODIFIER CAS Q-LEARNING
                bool vitesseMajo= false; bool Nosmooth=true;
                vitesse_apprise = Q_learning(Nosmooth,i, vitesseMajo, Energie_res,Matrice_transition,Energie,alpha,vitesse_apprise,indice_etat_courant_reduit, indice_etat_suivant_reduit, VitesseMin, VitesseMax,max_vitesse,Espace_detat_reduit_appris);
                
                //                // @MODIFIER CAS R-LEARNING
                //                vitesse_apprise = R_learning(Matrice_transition,Energie,alpha,vitesse_apprise,indice_etat_courant_reduit, indice_etat_suivant_reduit, VitesseMin, VitesseMax,max_vitesse,Espace_detat_reduit_appris, average_value_Rleanring);
                if (i>200000000) {
                        if(i%1000000==0)
                                cout << average_value_Rleanring << endl;
                }
                if (indice_etat_suivant_reduit==20) {
                        k++;
                }
                if (indice_etat_suivant_reduit==20 && k%1000==0 && i >100000000) {
                        k++;
                        cout << Energie_res[indice_etat_suivant_reduit];
                        cout << vitesse_apprise << endl;
                }
                
                //                if (affiche) {
                //                        cout << "alpha " << alpha << endl;
                //                        cout << Espace_detat_reduit_appris[indice_etat_suivant_reduit] << " applique " << vitesse_apprise << endl;
                //                }
                
                Etat_courant_reduit.clear(); NewTache.clear();NewTache.push_back(0);NewTache.push_back(0);
                
                // @MODIFIER nbre de passage minimal à vérifier pour s'arrêter
                //                int test=0;
                //                for (int y=0; y<nbre_passage.size(); y++) {
                //                        if (nbre_passage[y]>40)
                //                                test++;
                //                }
                //                if (test==Espace_detat_reduit_appris.size()) {
                //                        passagegg=false;
                //                }
                i++;
        }
        
        if (i!=1) {
                for (int ll=0; ll< Energie.size(); ll++) {
                        cout << "etat n° " << ll <<  endl;
                        for (int kl=0; kl<Energie[ll].size();kl++) {
                                cout << Energie[ll][kl] << "  " << Energie_res[ll][kl] << endl;
                                cout << Energie[ll][kl] - Energie_res[ll][kl] << endl;
                        }
                }
        }
        
        cout << endl;
        for (int lll=0; lll<Espace_detat_reduit_appris.size();lll++) {
                cout << "===================== " << VitesseMin[lll] <<  endl;
                cout << Espace_detat_reduit_appris[lll];
                cout << Energie[lll];
                cout << Matrice_transition[lll] << endl;
        }
        cout << "taille " << Espace_detat_reduit_appris.size() << endl;
        cout << Espace_detat_reduit_appris;
        
        //        // @DONE pour gérer la précision
        //        for (int ill=0; ill<Energie.size(); ill++) {
        //                for (int kll=0; kll<Energie[ill].size(); kll++) {
        //                        //précision à 10^-5
        //                        Energie[ill][kll] = floor(Energie[ill][kll]*100000);
        //                }
        //        }
        for (int i=0; i<Energie.size(); i++) {
                vitesse_gen.push_back((int)(min_element(Energie[i].begin(), Energie[i].end())-Energie[i].begin())+VitesseMin[i]);
        }
        
        for (int i=0; i<Espace_detat_reduit_appris.size();i++) {
                cout << "===================== " << i <<  endl;
                cout << Espace_detat_reduit_appris[i];
                cout << vitesse_gen[i] << endl;
        }
        cout << "nbre passage :  " << nbre_passage;
        vector<vector<double> > test = Energie-Energie_res;
        cout << "Diff entre les deux derniers vecteurs d'énergie: " << test << endl;
        
        vector<int>::iterator it0 = min_element(nbre_passage.begin(), nbre_passage.end());
        cout << " ==================== PROPORTION DE PASSAGE ============================ " << endl;
        cout << "proportion nbre etat max vs nbre etat min :  " << (double)*max_element(nbre_passage.begin(), nbre_passage.end())/ (double)*min_element(nbre_passage.begin(), it0) << endl;
        cout << "nbre dans l'etat minimal : " << *min_element(nbre_passage.begin(), it0)  << " --- et dans l'etat maximal : " << *max_element(nbre_passage.begin(), nbre_passage.end()) << endl;
        cout << endl;
        
        return 0;
}

