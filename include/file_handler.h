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

int vagtplan_uge(struct tm dato, int *aar, int *uge);
FILE *aabn_gammel_vagtplan(int aar, int uge);
int indlaes_tidligere_vagter(vagt_t vagter[], int antal_vagter,
                             vagt_t tidligere[], int max_antal,
                             int *historik_fundet);

#endif