#include <stdio.h>
#include "automatic_schedule.h"
#include "greedy.h"
#include "local_search.h"

void automatisk_vagtplan(void) {

    // Genererer den indledende vagtplan.
    if (greedy_algoritme() == 1) {
    printf("greedy er færdig\n");
        // Optimerer vagtplanen.
        local_search_algoritme();
    }
}