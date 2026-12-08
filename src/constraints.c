#include <string.h>
#include <time.h>

#include "constraints.h"
#include "types.h"

// Funktion der tjekker om medarbejderens rolle passer til vagten
int korrekt_rolle(medarbejder_t m, vagt_t v) {
    if (strcmp(m.rolle, v.rolle) == 0) {
        return 1;
    }

    return 0;
}

// Tjekker om to vagter overlapper
int overlapper(vagt_t v1, vagt_t v2) {
    time_t start1 = mktime(&v1.start);
    time_t slut1 = mktime(&v1.slut);

    time_t start2 = mktime(&v2.start);
    time_t slut2 = mktime(&v2.slut);

    if (start1 < slut2 && start2 < slut1) {
        return 1;
    }

    return 0;
}

// Tjekker om der er mindst 11 timers hviletid mellem to vagter
int hviletid(vagt_t v1, vagt_t v2) {
    time_t start1 = mktime(&v1.start);
    time_t slut1 = mktime(&v1.slut);

    time_t start2 = mktime(&v2.start);
    time_t slut2 = mktime(&v2.slut);

    // difftime beregner forskellen mellem to tidspunkter i sekunder.
    // Vi trækker den ene vagts sluttidspunkt fra den anden vagts starttidspunkt.
    // 11 * 3600 omregner 11 timer til sekunder.
    // Vi bruger ||, da vi ikke ved, hvilken vagt der kommer først.

    if (difftime(start2, slut1) >= 11 * 3600 ||
        difftime(start1, slut2) >= 11 * 3600) {

        return 1;
        }

    return 0;
}