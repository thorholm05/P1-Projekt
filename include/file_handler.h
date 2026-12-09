#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "types.h"

void opret_medarbejder(medarbejder_t ny);
void opret_vagter(vagt_t ny);
int indlaes_medarbejdere(medarbejder_t medarbejdere[]);
int indlaes_vagter(vagt_t vagter[], int max_antal);

#endif