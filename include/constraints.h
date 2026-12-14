#ifndef CONSTRAINTS_H
#define CONSTRAINTS_H

#include "types.h"

int korrekt_rolle(medarbejder_t m, vagt_t v);
int korrekt_alder(medarbejder_t m, vagt_t v);
int overlapper(vagt_t v1, vagt_t v2);
int hviletid(vagt_t v1, vagt_t v2);
int ugentligt_fridoegn(medarbejder_t m, vagt_t v,
                       vagt_t vagter[], int antal_vagter,
                       vagt_t tidligere[], int antal_tidligere,
                       int historik_fundet);
int kan_tildeles(medarbejder_t m, vagt_t v,
                 vagt_t vagter[], int antal_vagter,
                 vagt_t tidligere[], int antal_tidligere,
                 int historik_fundet);


#endif