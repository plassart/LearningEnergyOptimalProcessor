//
//  main.cpp
//  Unittest
//
//  Created by Stéphan on 26/05/2020.
//  Copyright © 2020 Stéphan. All rights reserved.
//

#include <iostream>
#include <boost/functional/hash.hpp>

//#include "../finite_case/shortest_path.cpp"
#include "shortest_path.hpp"
#include "../finite_case/output_R.cpp"
#include "../finite_case/print_functions.cpp"
#include "../finite_case/backward_resolution.cpp"
#include "../finite_case/Learning.cpp"
#include "../finite_case/LearningArrival.cpp"


int main(int argc, const char * argv[]) {
    cout << "Test de la fonction d'apprentissage pour l'ajout d'un ou plusieurs jobs et l'utilisation d'une vitesse de processeur \n";
    cout << "Test of fucntions used in RealAlgoSimuVitAppHash()\n";
    /** TODO test the function of the learning program **/
    //    test();
    //    Shortest_path_example();
    
    // Test function ShiftAjout
    vector<int> Job1 = {7,2};
    vector<vector<int> > EcheanceTailleMDP;
    EcheanceTailleMDP.push_back(Job1);
    
    cout << "\n=> test function ShiftAjout, Present jobs (deadline, size list), (size=2,7) : " << endl;
    Affiche(EcheanceTailleMDP);
    
    cout << "- Adding job (size = 3,8), new deadline at end : " << endl;
    ShiftAjout(EcheanceTailleMDP,3,8);
    Affiche(EcheanceTailleMDP);
    
    cout << "- Adding job (size = 2,6), between two deadlines : " << endl;
    ShiftAjout(EcheanceTailleMDP,2,6);
    Affiche(EcheanceTailleMDP);
    
    cout << "- Adding job (size = 3,2), new deadline at top : " << endl;
    ShiftAjout(EcheanceTailleMDP,3,2);
    Affiche(EcheanceTailleMDP);
    
    cout << "- Adding job (size = 5,1), same deadline : " << endl;
    ShiftAjout(EcheanceTailleMDP,5,1);
    Affiche(EcheanceTailleMDP);
    
    // Test function ApplicationVitesse
    cout << "\n=> Apply processor speed, test function ApplicationVitesse : " << endl;
    double vitessecourante = 1;
    map<int,int> listeC={{0,0},{1,1},{2,2},{3,3},{4,4},{5,5},{6,6},{7,7},{8,8}};
    map<int,int> listeD={{1,1},{2,2},{3,3},{4,4},{5,5}};
    
    cout << "- With current speed 1 applied without job removal " << endl;
    ApplicationVitesse(EcheanceTailleMDP,vitessecourante,listeC,listeD);
    Affiche(EcheanceTailleMDP);
    
    cout << "- With current speed applied 3 with job removal in the first list " << endl;
    ApplicationVitesse(EcheanceTailleMDP,3,listeC,listeD);
    Affiche(EcheanceTailleMDP);
    
    cout << "- With current speed applied 4 with several job removal" << endl;
    ApplicationVitesse(EcheanceTailleMDP,4,listeC,listeD);
    Affiche(EcheanceTailleMDP);
    
    cout << "- With current speed applied 3 with several job removal with one not entirely" << endl;
    ApplicationVitesse(EcheanceTailleMDP,3,listeC,listeD);
    Affiche(EcheanceTailleMDP);
    
    cout << "- With current speed applied 4 with no remaining jobs" << endl;
    ApplicationVitesse(EcheanceTailleMDP,4,listeC,listeD);
    Affiche(EcheanceTailleMDP);
    
    // Test function CalculEtatMDP
    cout << "\n=> Study the state of the MDP, test function CalculEtatMDP, CalculEtatOA : " << endl;
    vector<int> Job2 = {7,2};
    vector<vector<int> > EcheanceTailleMDP2;
    EcheanceTailleMDP2.push_back(Job2);
    ShiftAjout(EcheanceTailleMDP2,3,8);
    ShiftAjout(EcheanceTailleMDP2,2,6);
    ShiftAjout(EcheanceTailleMDP2,3,2);
    ShiftAjout(EcheanceTailleMDP2,5,1);
    cout << "- Set of jobs created : \n";
    Affiche(EcheanceTailleMDP2);
    
    vector<int> EtatMDP, EtatOA;
    cout << "- With a missing deadline" << endl;
    cout << "test MDP : " << endl;
    CalculEtatMDP(EcheanceTailleMDP2,listeD,listeC,5,EtatMDP);
    Affiche(EtatMDP);
    cout << "\ntest OA : " << endl;
    CalculEtatOA(EcheanceTailleMDP2,listeD,listeC,5,EtatOA);
    Affiche(EtatOA);
    cout << endl;
    
    cout << "- With no first deadline" << endl;
    ApplicationVitesse(EcheanceTailleMDP2,8,listeC,listeD);
    Affiche(EcheanceTailleMDP2); cout << endl;
    cout << "test MDP : " << endl;
    CalculEtatMDP(EcheanceTailleMDP2,listeD,listeC,5,EtatMDP);
    Affiche(EtatMDP);
    cout << "\ntest OA : " << endl;
    CalculEtatOA(EcheanceTailleMDP2,listeD,listeC,5,EtatOA);
    Affiche(EtatOA);
    cout << endl;
    
    cout << "- No job with maximal deadline" << endl;
    ShiftAjout(EcheanceTailleMDP2,3,4);
    Affiche(EcheanceTailleMDP2); cout << endl;
    cout << "test MDP : " << endl;
    CalculEtatMDP(EcheanceTailleMDP2,listeD,listeC,5,EtatMDP);
    Affiche(EtatMDP);
    cout << "\ntest OA : \n";
    CalculEtatOA(EcheanceTailleMDP2,listeD,listeC,5,EtatOA);
    Affiche(EtatOA);
    cout << endl;
    
    // Test function calcul_vitesse_OA
    cout << "\n=> Study the OA speed on the state with traces approximation, test function Calcul_vitesse_OA :\n ";
    assert(calcul_vitesse_OA(EtatOA)==3);
    cout << "OK\n";
    
    // Test
    Job2 = {2,4};
    vector<vector<int> > EcheanceTailleMDP3;
    EcheanceTailleMDP3.push_back(Job2);
    ShiftAjout(EcheanceTailleMDP3,2,1);
    ApplicationVitesse(EcheanceTailleMDP3,6,listeC,listeD);
    Affiche(EcheanceTailleMDP3);
    
    // Test function RealAlgoSimuVitAppHash()
    
    //@TODO Test function Changement_Etat_Espace_Compact()
    cout << "\n=> Study the state change on the remaining work function, test function Changement_Etat_Espace_Compact() :\n ";
    cout << "TODO" << endl;
    
    vector<int> etatSuiv, etatPrec = {4,8,12};
    vitessecourante = 4;
    vector<vector<int> > espace_detat_init;
    ChangementEtatTravailRestant(etatPrec,etatSuiv,vitessecourante,3,3);
    Affiche(etatPrec); cout << " => "; Affiche(etatSuiv); cout << endl;
    
    cout << "- All remaining work executed" << endl;
    vitessecourante = 12;
    ChangementEtatTravailRestant(etatPrec,etatSuiv,vitessecourante,0,0);
    Affiche(etatPrec); cout << " => "; Affiche(etatSuiv); cout << endl;
    
    
    // Test function calcul_OA_espace_gen()
    cout << "\n=> Study the OA speed on the state, test function calcul_OA_espace_gen() :\n ";
    vector<int> etat1 = {0,2,4};
    assert(calcul_OA_espace_gen(etat1)==2);
    // Test state 0
    etat1 = {0,0,0,0};
    assert(calcul_OA_espace_gen(etat1)==0);
    // Test fixed speed
    etat1 = {8,8,8,8,8};
    assert(calcul_OA_espace_gen(etat1)==8);
    // Test online slope before the end with a plate
    etat1 = {0,4,4,5};
    assert(calcul_OA_espace_gen(etat1)==2);
    // Test online slope at the end with a plate, not critical
    etat1 = {0,8,9,9,9};
    assert(calcul_OA_espace_gen(etat1)==4);
    // Test online slope at the end with a plate, critical
    etat1 = {0,2,4,8,8};
    assert(calcul_OA_espace_gen(etat1)==2);
    cout << "OK\n";
    
    
    
    cout << endl;
    
    return 0;
}
