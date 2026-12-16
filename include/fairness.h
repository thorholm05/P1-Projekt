#ifndef FAIRNESS_H
#define FAIRNESS_H

#include "types.h"

double relativ_afvigelse(medarbejder_t m);
double kvadreret_afvigelse(medarbejder_t m);
double minimax(medarbejder_t medarbejdere[], int antal_medarbejdere, medarbejder_t* stoerst);
double samlet_omkostning(medarbejder_t medarbejdere[], int antal_medarbejdere);
double prioriterings_funktion(medarbejder_t m);
void minimax_greedy(medarbejder_t medarbejdere[], int antal_medarbejdere, medarbejder_t* hoejest);
double historisk_omkostning(medarbejder_t medarbejdere[], int antal_medarbejdere);
int beregn_historisk_afvigelse(medarbejder_t medarbejdere[],
                              int antal_medarbejdere,
                              vagt_t tidligere[], int antal_tidligere,
                              int historik_fundet);
#endif