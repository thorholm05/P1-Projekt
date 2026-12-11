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
    FILE *vagter_file = fopen("../src/vagtplaner/vagter.txt", "a");

    if (vagter_file == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        exit(EXIT_FAILURE);
    }

    fprintf(vagter_file,
            "%d %02d-%02d-%04d %02d:%02d %02d-%02d-%04d %02d:%02d %s %d %d\n",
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
            ny.medarbejder_id,
            ny.minimumsalder);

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
    while (antal < MAX_MEDARBEJDER &&
           fscanf(medarbejder_file, "%d %49s %d %29s %d %d",
                  &m.id, m.navn, &m.alder, m.rolle,
                  &m.oenskedeTimer, &m.tildelteTimer) == 6) {

        // Gemmer medarbejderen i arrayet
        medarbejdere[antal] = m;

        // Går videre til næste plads
        antal++;
                  }

    fclose(medarbejder_file);

    // Returnerer indlæste medarbejdere
    return antal;
}

// Indlæser én vagt fra en linje i tekstfilen.
// Gamle vagtplaner uden minimumsalder læses med minimumsalder 0.
int laes_vagt(FILE *fil, vagt_t *v) {
    char linje[256];
    char ekstra;
    int position = 0;
    int resultat;

    if (fgets(linje, sizeof(linje), fil) == NULL) {
        return EOF;
    }

    resultat = sscanf(linje,
                      "%d %d-%d-%d %d:%d %d-%d-%d %d:%d %29s %d%n",
                      &v->id,
                      &v->start.tm_mday,
                      &v->start.tm_mon,
                      &v->start.tm_year,
                      &v->start.tm_hour,
                      &v->start.tm_min,
                      &v->slut.tm_mday,
                      &v->slut.tm_mon,
                      &v->slut.tm_year,
                      &v->slut.tm_hour,
                      &v->slut.tm_min,
                      v->rolle,
                      &v->medarbejder_id,
                      &position);

    if (resultat != 13) {
        return 0;
    }

    // Minimumsalderen er det sidste tal på linjen i det nye filformat.
    v->minimumsalder = 0;
    resultat = sscanf(linje + position, " %d %c",
                      &v->minimumsalder, &ekstra);

    if (resultat != EOF && resultat != 1) {
        return 0;
    }

    if (v->minimumsalder != 0 && v->minimumsalder != 18) {
        return 0;
    }

    return 1;
}

// Indlæser alle vagter i et array
int indlaes_vagter(vagt_t vagter[], int max_antal) {
    FILE *fil = fopen("../src/vagtplaner/vagter.txt", "r");

    if (fil == NULL) {
        printf("Vagtfilen kunne ikke åbnes.\n");
        return -1;
    }

    vagt_t v = {0};
    int antal = 0;
    int resultat;

    while ((resultat = laes_vagt(fil, &v)) == 1) {

        if (antal >= max_antal) {
            printf("Der er for mange vagter.\n");
            fclose(fil);
            return -1;
        }

        // Tilpasser datoerne til struct tm
        v.start.tm_mon -= 1;
        v.start.tm_year -= 1900;

        v.slut.tm_mon -= 1;
        v.slut.tm_year -= 1900;

        v.start.tm_isdst = -1;
        v.slut.tm_isdst = -1;

        vagter[antal] = v;
        antal++;
    }

    if (resultat != EOF || ferror(fil)) {
        printf("Fejl ved indlæsning af vagter.\n");
        fclose(fil);
        return -1;
    }

    fclose(fil);
    return antal;
}
