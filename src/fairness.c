#include <stdlib.h>
#include "fairness.h"
#include "types.h"

// Beregner medarbejderens afvigelse
double relativ_afvigelse(medarbejder_t m) {
    if (m.oenskedeTimer <= 0) {
        return -1;
    }

    int afvigelse = abs(m.oenskedeTimer - m.tildelteTimer);

    return (double)afvigelse * afvigelse
           / m.oenskedeTimer * 100;
}