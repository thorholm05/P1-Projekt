#ifndef FAIRNESS_H
#define FAIRNESS_H

#include "types.h"

double relativ_afvigelse(medarbejder_t m);
double minimax(medarbejder_t medarbejdere[], int antal_medarbejdere, medarbejder_t* stoerst);
double prioriterings_funktion(medarbejder_t m);
void minimax_greedy(medarbejder_t medarbejdere[], int antal_medarbejdere, medarbejder_t* hoejest);
#endif