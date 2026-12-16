#include <stdio.h>
#include "automatic_schedule.h"
#include "greedy.h"
#include "local_search.h"

// Samler den automatiske vagtplanlægning i en funktion.
// Local Search køres kun, hvis Greedy har oprettet en vagtplan uden fejl.
void automatisk_vagtplan(void) {

    // Genererer den indledende vagtplan.
    if (greedy_algoritme() == 1) {
    printf("greedy er færdig\n");
        // Optimerer vagtplanen med local search.
        local_search_algoritme();
    }
}