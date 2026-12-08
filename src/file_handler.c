#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "employee.h"
#include "types.h"
#include "file_handler.h"

void opret_medarbejder(medarbejder_t ny) {
    FILE *medarbejder_file = fopen("../src/medarbejder.txt", "a");

    if (medarbejder_file == NULL) {
        printf("Filen kunne ikke åbnes.\n");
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

void opret_vagter(vagt_t ny) {
    FILE *vagter_file = fopen("../src/vagter.txt", "a");

    if (vagter_file == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        exit(EXIT_FAILURE);
    }

    fprintf(vagter_file,
            "%d %02d-%02d-%04d %02d:%02d %02d-%02d-%04d %02d:%02d %s %d\n",
            ny.id,
            ny.start.tm_mday,
            ny.start.tm_mon + 1,
            ny.start.tm_year + 1900,
            ny.start.tm_hour,
            ny.start.tm_min,
            ny.slut.tm_mday,
            ny.slut.tm_mon + 1,
            ny.slut.tm_year + 1900,
            ny.slut.tm_hour,
            ny.slut.tm_min,
            ny.rolle,
            ny.medarbejder_id);

    fclose(vagter_file);
}


