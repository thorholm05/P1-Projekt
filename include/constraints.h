#ifndef CONSTRAINTS_H
#define CONSTRAINTS_H

#include "types.h"

int korrekt_rolle(medarbejder_t m, vagt_t v);
int overlapper(vagt_t v1, vagt_t v2);
int hviletid(vagt_t v1, vagt_t v2);

#endif