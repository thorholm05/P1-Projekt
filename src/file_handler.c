#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "employee.h"
#include "types.h"
#include "file_handler.h"

void opret_medarbejder(medarbejder_t ny) {
    FILE *medarbejder_file = fopen("medarbejder.txt", "a");

    if (medarbejder_file == NULL) {
        printf("Filen kunne ikke aabnes.\n");
        exit(EXIT_FAILURE);
    }

    fprintf(medarbejder_file, "%d %s %d %s %d %d\n",
            ny.id,
            ny.navn,
            ny.alder,
            ny.rolle,
            ny.oenskedeTimer,
            ny.tildelteTimer);

    fclose(medarbejder_file);
}


