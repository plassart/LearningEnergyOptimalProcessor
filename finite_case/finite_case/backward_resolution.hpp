
//
//  backward_resolution.hpp
//  finite_case
//
//  Created by Stéphan on 02/05/2017.
//  Copyright © 2017 Stéphan. All rights reserved.
//

#ifndef backward_resolution_hpp
#define backward_resolution_hpp

#include <cstdio>
#include <cstdlib>
#include <vector>
#include <iostream>
#include <iomanip>
#include <ctime>
#include <numeric>
#include <map>
#include <iostream>
#include <math.h>
#include <map>

using namespace std;

struct Job {
    int period;
    int taille;
    int deadline;
    double arrival_rate;
    double execution_time_rate;
    Job (){
        period=0;
        taille=0;
        deadline=0;
        arrival_rate=0;
    };
    ~Job () {};
};

/*********** SURCHARGE d'opérateur pour la classe vector ***********/
template <class Ty, class Alloc, typename T>
std::vector<Ty,Alloc>& operator*=(std::vector<Ty,Alloc> & this_, T v_)
{
    for( std::size_t i = 0; i < this_.size(); ++i) this_[i]*= (Ty)v_; // C++11
    return this_;
}

template <class Ty, class Alloc, class T>
std::vector<Ty,Alloc> operator*(std::vector<Ty,Alloc> const & A, T const & a)
{
    std::vector<Ty,Alloc> tmp(A);
    tmp *= a;
    return tmp;
}

// soustrait une constante a tous les elements de mon vecteur
template <class Ty, class Alloc, typename T>
std::vector<Ty,Alloc>& operator-=(std::vector<Ty,Alloc> & this_, T v_)
{
    for( std::size_t i = 0; i < this_.size(); ++i) this_[i]-= (Ty)v_; // C++11
    return this_;
}

template <class Ty, class Alloc, class T>
std::vector<Ty,Alloc> operator-(std::vector<Ty,Alloc> const & A, T const & a)
{
    std::vector<Ty,Alloc> tmp(A);
    tmp -= a;
    return tmp;
}
// additionne une constante a tous les elements de mon vecteur
template <class Ty, class Alloc, typename T>
std::vector<Ty,Alloc>& operator+=(std::vector<Ty,Alloc> & this_, T v_)
{
    for( std::size_t i = 0; i < this_.size(); ++i) this_[i]-= (Ty)v_; // C++11
    return this_;
}

template <class Ty, class Alloc, class T>
std::vector<Ty,Alloc> operator+(std::vector<Ty,Alloc> const & A, T const & a)
{
    std::vector<Ty,Alloc> tmp(A);
    tmp += a;
    return tmp;
}
template <class Ty, class Alloc, class T>
std::vector<Ty,Alloc> operator*(T const & a, std::vector<Ty,Alloc> const & A)
{
    std::vector<Ty,Alloc> tmp(A);
    tmp *= a;
    return tmp;
}

template <class Ty, class Alloc, class T>
std::vector<Ty,Alloc> operator/(std::vector<Ty,Alloc> const & A, T const & a)
{
    std::vector<Ty,Alloc> tmp(A);
    tmp *= 1/a;
    return tmp;
}

template <class Ty, class Alloc>
std::vector<Ty,Alloc> operator+(std::vector<Ty,Alloc> const & A, std::vector<Ty,Alloc> const & B)
{
    std::vector<Ty,Alloc> tmp(A);
    for( std::size_t i = 0; i < A.size(); ++i) tmp[i] = A[i] + B[i]; // C++11
    return tmp;
}

template <class Ty, class Alloc>
std::vector<Ty,Alloc> operator-(std::vector<Ty,Alloc> const & A, std::vector<Ty,Alloc> const & B)
{
    std::vector<Ty,Alloc> tmp(A);
    for( std::size_t i = 0; i < A.size(); ++i) tmp[i] = A[i] - B[i]; // C++11
    return tmp;
}

template <class Ty, class Alloc>
std::ostream &operator<<(std::ostream &out, std::vector<Ty,Alloc> &vecteur) {
    for( std::size_t i = 0; i < vecteur.size(); ++i) cout << std::setprecision(12) << vecteur[i] << ','; // C++11
    cout << endl;
    return out;
}

void Affiche(const vector<double> & vecteur);
void Affiche(const vector<int> & vecteur);
void Affiche(const vector<vector<vector<double> > > & vecteur);
void Affiche(const vector<vector<double> > & vecteur);
void Affiche(const vector<vector<int> > & vecteur);
void Affiche_int(const vector<vector<vector<int> > > & vecteur);
vector<int> Affiche(vector<int> & vecteur, int scalaire);
vector<int> add_vector(vector<int> & vecteur1, vector<int> & vecteur2);

double cout_nrj(const double & vitesse, double vitesseMax);

vector<vector<double> > calculEspaceDetat(vector<vector<double> > & nombre,int k,int size,int max_deadline,int borne);
vector<vector<double> > creation_espace_detat(int max_size, int max_deadline, vector<vector<double> > & espace_detat);
vector<vector<int> > creation_espace_detat(int max_size, int max_deadline, vector<vector<int> > & espace_detat);

double calcul_vitesse_OA(int etat,vector<vector<double> > espace_detat_init);
double calcul_vitesse_OA(vector<double> & nvel_etat_OA);
double calcul_vitesse_OA(vector<int> & nvel_etat_OA);
double calcul_vitesse_OAtrace(bool trace,vector<int> & nvel_etat_OA, map<int,int> & listeC);


#endif /* backward_resolution_hpp */
