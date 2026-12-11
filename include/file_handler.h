#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include <stdio.h>
#include "types.h"
#define MAX_MEDARBEJDER 50
void opret_medarbejder(medarbejder_t ny);
void opret_vagter(vagt_t ny);
int indlaes_medarbejdere(medarbejder_t medarbejdere[]);
int laes_vagt(FILE *fil, vagt_t *v);
int indlaes_vagter(vagt_t vagter[], int max_antal);

#endif