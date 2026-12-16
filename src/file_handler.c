#include <math.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "employee.h"
#include "types.h"
#include "file_handler.h"


// Tilføjer en ny medarbejder sidst i medarbejderfilen.
// Append-tilstand (a) bevarer de eksisterende medarbejdere.
void opret_medarbejder(medarbejder_t ny) {
    FILE *medarbejder_file = fopen("../src/medarbejder.txt", "a");

    if (medarbejder_file == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        exit(EXIT_FAILURE);
    }

    fprintf(medarbejder_file, "%d %s %d %s %d %d %.2lf\n",
            ny.id,
            ny.navn,
            ny.alder,
            ny.rolle,
            ny.oenskedeTimer,
            ny.tildelteTimer,
            ny.afvigelse);

    fclose(medarbejder_file);
}

// Tilføjer en ny vagt sidst i vagtfilen uden at overskrive de
// øvrige vagter. Måned og år konverteres fra struct tm til kalenderformat.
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

    int antal = 0;
    // antal holder styr på, hvor mange medarbejdere der er indlæst,
    // og hvilken plads i arrayet den næste medarbejder skal gemmes på.

    while (antal < MAX_MEDARBEJDER &&
           fscanf(medarbejder_file, "%d %49s %d %29s %d %d %lf",
                  &m.id,
                  m.navn,
                  &m.alder,
                  m.rolle,
                  &m.oenskedeTimer,
                  &m.tildelteTimer,
                  &m.afvigelse) == 7) {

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

    // Kontrollerer varigheden, også når vagter er indtastet direkte i tekstfilen.
    // Kopierne omregnes til struct tm-format uden at ændre de indlæste datoer.
    struct tm start_dato = v->start;
    struct tm slut_dato = v->slut;
    start_dato.tm_mon--;
    start_dato.tm_year -= 1900;
    start_dato.tm_isdst = -1;
    slut_dato.tm_mon--;
    slut_dato.tm_year -= 1900;
    slut_dato.tm_isdst = -1;

    time_t start = mktime(&start_dato);
    time_t slut = mktime(&slut_dato);

    if (start == (time_t)-1 || slut == (time_t)-1 || slut <= start ||
        (long long)difftime(slut, start) % 3600 != 0) {
        printf("Vagt %d har en ugyldig varighed. Brug hele timer.\n", v->id);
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

// Finder ISO-uge og ugeår ud fra en normaliseret struct tm.
int vagtplan_uge(struct tm dato, int *aar, int *uge) {
    dato.tm_isdst = -1;
    if (mktime(&dato) == (time_t)-1) {
        return 0;
    }

    // Torsdagen bestemmer ugeåret, også ved årsskifte.
    dato.tm_mday += 3 - (dato.tm_wday + 6) % 7;
    dato.tm_isdst = -1;
    if (mktime(&dato) == (time_t)-1) {
        return 0;
    }

    *aar = dato.tm_year + 1900;
    *uge = dato.tm_yday / 7 + 1;
    return 1;
}

// Åbner en gammel vagtplan ud fra ugenummeret.
FILE *aabn_gammel_vagtplan(int uge) {
    char filnavn[200];
    snprintf(filnavn, sizeof(filnavn),
             "../src/vagtplaner/gammel_vagtplan_%d.txt", uge);

    return fopen(filnavn, "r");
}

// Indlæser den foregående uges vagter separat fra den aktuelle plan.
// historik_fundet = 0 betyder, at tidligere fritid ikke kan dokumenteres.
int indlaes_tidligere_vagter(vagt_t vagter[], int antal_vagter,
                             vagt_t tidligere[], int max_antal,
                             int *historik_fundet) {
    *historik_fundet = 0;
    if (antal_vagter <= 0) {
        return 0;
    }

    int aar, uge;
    if (!vagtplan_uge(vagter[0].start, &aar, &uge)) {
        return -1;
    }

    // Programmet planlægger en ISO-uge ad gangen.
    for (int i = 1; i < antal_vagter; i++) {
        int vagt_aar, vagt_uge;
        if (!vagtplan_uge(vagter[i].start, &vagt_aar, &vagt_uge) ||
            vagt_aar != aar || vagt_uge != uge) {
            printf("Den aktuelle vagtplan skal omfatte én uge.\n");
            return -1;
        }
    }

    struct tm sidste_uge = vagter[0].start;
    sidste_uge.tm_mday -= 7;
    if (!vagtplan_uge(sidste_uge, &aar, &uge)) {
        return -1;
    }

    FILE *fil = aabn_gammel_vagtplan(uge);
    if (fil == NULL) {
        if (errno == ENOENT) {
            printf("Vagtplan for %d uge %d findes ikke.\n", aar, uge);
            printf("Hviletid på tværs af uger kan ikke kontrolleres.\n");
            return 0;
        }
        printf("Fejl ved åbning af tidligere vagtplan.\n");
        return -1;
    }

    vagt_t v = {0};
    int antal = 0;
    int resultat;

    while ((resultat = laes_vagt(fil, &v)) == 1) {
        v.start.tm_mon--;
        v.start.tm_year -= 1900;
        v.slut.tm_mon--;
        v.slut.tm_year -= 1900;
        v.start.tm_isdst = -1;
        v.slut.tm_isdst = -1;

        int vagt_aar, vagt_uge;
        if (antal >= max_antal ||
            !vagtplan_uge(v.start, &vagt_aar, &vagt_uge) ||
            vagt_uge != uge) {
            fclose(fil);
            printf("Fejl i tidligere vagtplan.\n");
            return -1;
        }
        // Filnavnet indeholder ikke årstal. Kontrollér derfor selve datoen.
        if (vagt_aar != aar) {
            fclose(fil);
            if (antal == 0) {
                printf("Vagtplan for %d uge %d findes ikke.\n", aar, uge);
                printf("Den gemte vagtplan er fra et andet år.\n");
                return 0;
            }
            printf("Fejl: Tidligere vagtplan indeholder flere ugeår.\n");
            return -1;
        }

        tidligere[antal++] = v;
    }

    if (resultat != EOF || ferror(fil)) {
        fclose(fil);
        printf("Fejl ved læsning af tidligere vagter.\n");
        return -1;
    }

    fclose(fil);
    *historik_fundet = 1;
    return antal;
}
