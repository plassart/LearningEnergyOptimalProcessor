//
//  shortest_path.cpp
//  finite_case
//
//  Created by Stéphan on 02/10/2018.
//  Copyright © 2018 Stéphan. All rights reserved.
//

#include "shortest_path.hpp"
#include <iostream>
#include "backward_resolution.hpp" // pour la classe vector

int choix_direction(double nbre_alea, int action) {
        int direction=0;
        //        direction=action;
        if (nbre_alea<0.80) {
                direction = action%4;
        } else if (nbre_alea>=0.80 && nbre_alea <0.90) {
                direction =(action+1)%4;
        } else if (nbre_alea>=0.9 && nbre_alea <0.95) {
                direction=(action+2)%4;
        } else if (nbre_alea>=0.95) {
                direction=(action+3)%4;
        }
        if (direction==0)
                direction=4;
        return direction;
}

int print_direction(int direction, int & position, int & position_Mat_Qlearning) {
        int position_int=position;
        cout << "ancienne positon : " << position << endl;
        if (direction==1) {
                position_Mat_Qlearning=position;
                //                cout << "nord" << endl;
                position_int = position_int  - 6;
                if (position_int>=0 && position_int<=17) {
                        position=position_int;
                }
        } else if (direction==2) {
                position_Mat_Qlearning=position+18;
                //                cout << "est" << endl;
                if (position_int%6==5) {
                        position_int=position_int;
                } else {
                        position_int = position_int  + 1;
                }
                if (position_int>=0 && position_int<=17) {
                        position=position_int;
                }
        } else if (direction==3) {
                position_Mat_Qlearning=position+36;
                //                cout << "sud" << endl;
                position_int = position_int  + 6;
                if (position_int>=0 && position_int<=17) {
                        position=position_int;
                }
        } else if (direction==4) {
                //                cout << "ouest" << endl;
                position_Mat_Qlearning=position+54;
                if (position_int%6==0) {
                        position_int=position_int;
                } else {
                        position_int = position_int  -1;
                }
                if (position_int>=0 && position_int<=17) {
                        position=position_int;
                }
        }
        cout << "nouvelle position : " << position << endl;
        cout << "Qlearning: " << position_Mat_Qlearning  << endl;
        cout << endl;
        return 0;
}
int Affichage_path(vector<double> & res_position) {
        vector<double> affluence(17,0);
        for (int i=0; i<res_position.size();i++) {
                affluence[res_position[i]]++;
        }
        cout << " ______" << endl;
        for (int i=0; i< affluence.size(); i++) {
                if (i<6) {
                        if (i==0)
                                cout << "|";
                        if (affluence[i]!=0) {
                                cout << "+";
                        } else {
                                if (i==0) {
                                        cout << "+";
                                } else {
                                        cout << " ";
                                }
                        }
                } else if (i< 12) {
                        if (i==6) {
                                cout << "|";
                                cout << endl;
                                cout << "|";
                        }
                        if (affluence[i]!=0) {
                                cout << "+";
                        } else {
                                cout << " ";
                        }
                } else {
                        if (i==12) {
                                cout << "|";
                                cout << endl;
                                cout << "|";
                        }
                        if (affluence[i]!=0) {
                                cout << "+";
                        } else {
                                cout << " ";
                        }
                }
        }
        //cout << "+";
        cout << " |";
        cout << endl;
        cout << " ——————" << endl;
        return 0;
}
double reward(int position, int pos_reward_max) {
        double reward = 0;
        if (position==pos_reward_max) {
                reward=10;
        } else {
                reward=-1;
        }
        return reward;
}
double Max_value(vector<double > &  Matrice_Qlearning_prec,int position, int & nouvelle_direction) {
        double value = Matrice_Qlearning_prec[position];
        cout << Matrice_Qlearning_prec[position] << endl;
        int direction=1;
        for (int i=1; i<4; i++) {
                cout << Matrice_Qlearning_prec[position+18*i] << endl;
                if (Matrice_Qlearning_prec[position+18*i]>value) {
                        cout << "état testé: " << position+18*i << endl;
                        value = Matrice_Qlearning_prec[position+18*i];
                        direction=i+1;
                        cout << "direction induite; " << direction << endl;
                }
        }
        nouvelle_direction=direction;
        return value;
}

/** Shortest path example **/
/** CHAINE DE MARKOV A CHEMIN ETATS DEPLACEMENT **/
// Matrice des états : 3*6
int Shortest_path_example() {
        double nbre_alea, nbre_alea2, alpha = 1, gamma = 0.90, reward_total=0, epsilon=0.5;
        int i=1, direction= 0, position_prec,pos_reward_max,position=0, position_Mat_Qlearning;
        int action=1; // action initialisé à Nord
        
        vector<double> Matrice_Etat(18,0), Matrice_Qlearning(72,0), Matrice_Qlearning_prec = Matrice_Qlearning, res_position, res_action,res_direction;
        Matrice_Etat[0]=1;
        
        srand(10);
        
        for (int suite=0; suite < 1000; suite++) {
                // Critère d'arrêt à déterminer
                if (suite%1000==0)
                        cout << "STOP" << endl;
                
                position=0;position_Mat_Qlearning=0;
                res_position.clear(); reward_total=0; res_action.clear();res_direction.clear();
                Max_value(Matrice_Qlearning_prec,position,action);
                pos_reward_max=11; // etat terminal ou l'on arrête notre algo
                while (position!=11) {
                        position_prec=position;
                        Max_value(Matrice_Qlearning,position,action);
                        nbre_alea2 = rand()/(double)RAND_MAX;
                        nbre_alea = rand()/(double)RAND_MAX;
                        if (nbre_alea2>epsilon) {
                                // choix d'una action selon la politique
                                direction = choix_direction(nbre_alea,action);
                        } else {
                                cout << "RANDOM: " << nbre_alea << endl;
                                // choix d'une action aléatoire
                                for (int da=0; da<4; da++) {
                                        if (0.25*da<nbre_alea && nbre_alea<=0.25*(da+1)) {
                                                direction=da+1;
                                        }
                                }
                        }
                        cout << "action: " << action << " direction " << direction << endl;
                        print_direction(direction, position, position_Mat_Qlearning);
                        cout << "position_prec " << position_prec << " action : " << direction << " position " << position << endl;
                        res_position.push_back(position);res_action.push_back(action);res_direction.push_back(direction);
                        reward_total+=reward(position_prec,pos_reward_max);
                        alpha =1/(double)10;
                        cout << " Qlearning: " << position_Mat_Qlearning <<  " (" << position_prec << "," << direction << ")"<< endl;
                        cout << "value computed " << gamma * (double)Max_value(Matrice_Qlearning_prec,position,action) << "  " << (1-alpha)*Matrice_Qlearning_prec[position_Mat_Qlearning] << "  " <<(double)reward(position_prec,pos_reward_max)  << endl;
                        Matrice_Qlearning[position_Mat_Qlearning] = (1-alpha)* Matrice_Qlearning_prec[position_Mat_Qlearning] + alpha * ((double)reward(position_prec,pos_reward_max) + gamma * (double)Max_value(Matrice_Qlearning_prec,position,action));
                        Matrice_Qlearning_prec=Matrice_Qlearning;
                        cout << Matrice_Qlearning_prec;
                        for (int i=0; i<Matrice_Qlearning.size(); i++) {
                                if (i%18==0) {
                                        cout << endl;
                                        if (Matrice_Qlearning[i]<0) {
                                                cout << setprecision(3) <<  Matrice_Qlearning[i]<< "       ";
                                        } else {
                                                cout << setprecision(3) <<  " " << Matrice_Qlearning[i]<< "       ";
                                        }
                                } else {
                                        if (Matrice_Qlearning[i]<0) {
                                                cout << setprecision(3) <<  Matrice_Qlearning[i] << "       ";
                                        } else {
                                                cout << setprecision(3) << " " << Matrice_Qlearning[i] << "       ";
                                        }
                                }
                        }
                        cout << endl;
                        i++;
                }
                cout << Matrice_Qlearning.size() << endl;
                for (int i=0; i<Matrice_Qlearning.size(); i++) {
                        if (i%18==0) {
                                cout << endl;
                                if (Matrice_Qlearning[i]<0) {
                                        cout << setprecision(3) <<  Matrice_Qlearning[i]<< "       ";
                                } else {
                                        cout << setprecision(3) <<  " " << Matrice_Qlearning[i]<< "       ";
                                }
                        } else {
                                if (Matrice_Qlearning[i]<0) {
                                        cout << setprecision(3) <<  Matrice_Qlearning[i] << "       ";
                                } else {
                                        cout << setprecision(3) << " " << Matrice_Qlearning[i] << "       ";
                                }
                        }
                }
                cout << endl;
                cout << endl;
                cout << "action:    " << res_action << endl;
                cout << "direction: " <<  res_direction << endl;
                cout << "position:  " <<  res_position << endl;
                cout << endl;
                Affichage_path(res_position);
        }
        return 1;
}
