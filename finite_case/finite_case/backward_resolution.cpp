
//
//  backward_resolution.cpp
//  finite_case
//
//  Created by Stéphan on 02/05/2017.
//  Copyright © 2017 Stéphan. All rights reserved.
//

#include "backward_resolution.hpp"
#include "parser.hpp"
#include "config.hpp"
#include <algorithm>
#include <iterator>
#include <list>
#include <math.h>
#include <cmath>
#include <assert.h>
#include <fstream>
#include <iomanip>

using namespace std;

/***** AFFICHE VECTEUR ********/
void Affiche(const vector<double> & vecteur) {
    // utilisation d'un itérateur
    for (vector<double>::const_iterator i = vecteur.begin(); i != vecteur.end(); ++i)
        cout << *i << ' ';
    return void();
}
void Affiche(const vector<int> & vecteur) {
    // utilisation d'un itérateur
    for (vector<int>::const_iterator i = vecteur.begin(); i != vecteur.end(); ++i)
        cout << *i << ' ';
    return void();
}
/***** AFFICHE ESPACE DETAT ********/
void Affiche(const vector<vector<double> > & vecteur) {
    // utilisation d'un itérateur
    for (int i = 0; i < (int)vecteur.size(); i++) {
        cout << i << ":  "; Affiche(vecteur[i]); cout<<endl;
    }
    return void();
}
void Affiche(const vector<vector<vector<double> > > & vecteur){
    for (int i = 0; i < (int)vecteur.size(); i++) {
        cout << i << ":  "; Affiche(vecteur[i]); cout<<endl;
    }
    return void();
}

/***** AFFICHE ESPACE DETAT ********/
void Affiche(const vector<vector<int> > & vecteur) {
    // utilisation d'un itérateur
    for (int i = 0; i < (int)vecteur.size(); i++) {
        cout << "       "; Affiche(vecteur[i]); cout<<endl;
    }
    return void();
}
void Affiche_int(const vector<vector<vector<int> > > & vecteur){
    for (int i = 0; i < (int)vecteur.size(); i++) {
        cout << i << ":  "; Affiche(vecteur[i]); cout<<endl;
    }
    return void();
}

/***** AJOUT SCALAIRE ********/
vector<int> Affiche(vector<int> & vecteur, int scalaire) {
    for (int i = 0; i < (int)vecteur.size(); i++)
        vecteur.at(i) = vecteur.at(i) + scalaire;
    return vecteur;
}
/***** AJOUT VECTOR ********/
vector<int> add_vector(vector<int> & vecteur1, vector<int> & vecteur2) {
    vector<int> vecteur;
    for (int i = 0; i < (int)vecteur1.size(); i++)
        vecteur.at(i) = vecteur1.at(i) + vecteur2.at(i);
    return vecteur;
}

/***************************************************************************************************************************************/
// cout_nrj: coût énergétique lié à la vitesse => fonction de coût de backward itération (Ici fonction coût = fonction cubique)
//           donne le cout en fonction de la vitesse, choix d'une fonction quadratique pour commencer
//
// sortie:
//          double : energie, énergie consommé par le processeur sous une vitesse fixée
//_re
// entrée :
//          vitesse : vitesse à laquelle fonctionne le processeur
/***************************************************************************************************************************************/
double cout_nrj(const double & vitesse, double vitesseMax) {
    double energie;
    if (vitesse <=vitesseMax) {
        energie = vitesse*vitesse*vitesse;
    } else {
        energie = +INFINITY;
    }
    return energie;
}
/********************************** ESPACE DETAT ***********************************************/
/***********************************************************************************************/
//  calculEspaceDetat: crée l'espace detat adequat
//  Entrée: max_deadline, max_size, nbre_vitesse
//  Sortie: l'espace d'etat
/***********************************************************************************************/
vector<vector<double> > calculEspaceDetat(vector<vector<double> > & nombre,int k,int size,int max_deadline,int borne) {
    vector<vector<double> > new_nombre;
    if (k>0) {
        for (int i=0; i < nombre.size(); i++) {
            int fin = (max_deadline-k+1)*size - nombre.at(i).at(nombre.at(i).size()-1);
            for (int s=0; s < fin+1; s++) {
                vector<double> nombre_inter;
                nombre_inter.push_back(s);
                for (int k =0; k < nombre.at(i).size(); k++)
                    nombre_inter.push_back(nombre.at(i).at(k)+s);
                new_nombre.push_back(nombre_inter);
            }
        }
        return calculEspaceDetat(new_nombre,k-1,size,max_deadline,borne);
    } else {
        return nombre;
    }
}

/***********************************************************************************************/
// creationEspaceDetat: crée l'espace detat adequat
//
// sortie:
//          vector<vector<double> > espace_detat, espace d'état créé
//
// entrée :
//          max_size            : int, taille maximale d'une tache
//          max_deadline        : int, deadline maximale d'une tache
//          espace_detat        : vector<vector<double> >, espace d'état à remplir
/***********************************************************************************************/
vector<vector<double> > creation_espace_detat(int max_size, int max_deadline, vector<vector<double> > & espace_detat) {
    int borne = max_deadline * max_size;
    vector<vector<double> > nombre;
    for (int i=0; i<max_size+1; i++) {
        vector<double> val(1,i);
        nombre.push_back(val);
        val.pop_back();
    }
    espace_detat=nombre;
    espace_detat = calculEspaceDetat(espace_detat,max_deadline-1,max_size,max_deadline,borne);
    return espace_detat;
}

vector<vector<int> > calculEspaceDetat(vector<vector<int> > & nombre,int k,int size,int max_deadline,int borne) {
    vector<vector<int> > new_nombre;
    if (k>0) {
        for (int i=0; i < nombre.size(); i++) {
            int fin = (max_deadline-k+1)*size - nombre.at(i).at(nombre.at(i).size()-1);
            for (int s=0; s < fin+1; s++) {
                vector<int> nombre_inter;
                nombre_inter.push_back(s);
                for (int k =0; k < nombre.at(i).size(); k++)
                    nombre_inter.push_back(nombre.at(i).at(k)+s);
                new_nombre.push_back(nombre_inter);
            }
        }
        return calculEspaceDetat(new_nombre,k-1,size,max_deadline,borne);
    } else {
        return nombre;
    }
}

vector<vector<int> > creation_espace_detat(int max_size, int max_deadline, vector<vector<int> > & espace_detat) {
    int borne = max_deadline * max_size;
    vector<vector<int> > nombre;
    for (int i=0; i<max_size+1; i++) {
        vector<int> val(1,i);
        nombre.push_back(val);
        val.pop_back();
    }
    espace_detat = nombre;
    espace_detat = calculEspaceDetat(espace_detat,max_deadline-1,max_size,max_deadline,borne);
    return espace_detat;
}

double calcul_vitesse_OA(int etat,vector<vector<double> > espace_detat_init) {
    vector<double> pente;
    for (int i=0; i<espace_detat_init[etat].size(); i++)
        pente.push_back((double)espace_detat_init[etat][i]/(double)(i+1));
    return ceil(*max_element(pente.begin(), pente.end()));
}
double calcul_vitesse_OA(vector<double> & nvel_etat_OA) {
    vector<double> pente;
    for (int i=0; i<nvel_etat_OA.size(); i++)
        pente.push_back((double)nvel_etat_OA[i]/(double)(i+1));
    return ceil(*max_element(pente.begin(), pente.end()));
}
double calcul_vitesse_OA(vector<int> & nvel_etat_OA) {
    vector<double> pente;
    for (int i=0; i<nvel_etat_OA.size(); i++)
        pente.push_back((double)nvel_etat_OA[i]/(double)(i+1));
    LOG("pente: " << pente);
    return ceil(*max_element(pente.begin(), pente.end()));
}
double calcul_vitesse_OAtrace(bool trace, vector<int> & nvel_etat_OA,map<int,int> & listeC) {
    vector<double> pente;
    for (int i=0; i<nvel_etat_OA.size(); i++)
    pente.push_back((double)nvel_etat_OA[i]/(double)(i+1));
    
    double retour;
    if (trace) {
        retour = ceil(*max_element(pente.begin(), pente.end())/(double)(listeC.begin()->second));
    } else {
        retour = ceil(*max_element(pente.begin(), pente.end()));
    }
    return retour;
}



