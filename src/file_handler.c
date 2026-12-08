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

// Indlæser medarbejdere fra tekstfilen i et array,
// så Greedy og Local Search kan arbejde med medarbejdernes
// oplysninger uden at skulle åbne filen hver gang.
int indlaes_medarbejdere(medarbejder_t medarbejdere[]) {
    FILE *medarbejder_file = fopen("../src/medarbejder.txt", "r");

    if (medarbejder_file == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return -1;
    }

    medarbejder_t m;
    //m er en midlertidig struct, der bruges til at indlæse én medarbejder ad gangen.
    int antal = 0;
    //antal holder styr på, hvor mange medarbejdere der er indlæst,
    //og hvilken plads i arrayet den næste medarbejder skal gemmes på.

    // Indlæser én medarbejder ad gangen fra filen, gør plads til 50 medarbejdere
    while (antal < 50 &&
           fscanf(medarbejder_file, "%d %49s %d %29s %d %d",
                  &m.id, m.navn, &m.alder, m.rolle,
                  &m.oenskedeTimer, &m.tildelteTimer) == 6) {

        // Gemmer medarbejderen i arrayet
        medarbejdere[antal] = m;

        // Går videre til næste plads i arrayet
        antal++;
                  }

    fclose(medarbejder_file);

    // Returnerer indlæste medarbejdere
    return antal;
}
