#include <stdio.h>
#include <string.h>
#include "employee.h"
#include "types.h"
#include "file_handler.h"


void rediger_medarbejder() {
    int rediger_valg;

    printf("\n======= Rediger medarbejder =======\n");
    printf("1. Rediger information\n");
    printf("2. Slet medarbejder\n");
    printf("0. Tilbage\n");
    printf("Indtast valg: \n ");

    if (scanf("%d", &rediger_valg) != 1) {
        return;
    }

    switch (rediger_valg) {
        case 1:
            rediger_information();
            break;

        case 2:
            slet_medarbejder();
            break;

        case 0:
            break;

        default:
            printf("\n Ugyldigt valg.\n");
            break;
    }
}

void information_om_medarbejdere(void) {
    medarbejder_t m;

    FILE *fil = fopen("../src/medarbejder.txt", "r");

    if (fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return;
    }

    printf("\n======= Medarbejder =======\n");

    while (fscanf(fil, "%d %49s %d %29s %d %d",
                  &m.id,
                  m.navn,
                  &m.alder,
                  m.rolle,
                  &m.oenskedeTimer,
                  &m.tildelteTimer) == 6) {

        printf("\nID: %d\n", m.id);
        printf("Navn: %s\n", m.navn);
        printf("Alder: %d\n", m.alder);
        printf("Rolle: %s\n", m.rolle);
        printf("Ønskede timer: %d\n", m.oenskedeTimer);
        printf("Tildelte timer: %d\n", m.tildelteTimer);
        printf("\n==========================\n");
    }

    fclose(fil);
}

void indtast_info(void) {
    medarbejder_t ny;
    medarbejder_t m;
    int rolle_valg;
    int max_id = 0;

    FILE *fil = fopen("../src/medarbejder.txt", "r");

    if (fil != NULL) {

        while (fscanf(fil, "%d %49s %d %29s %d %d",
                      &m.id,
                      m.navn,
                      &m.alder,
                      m.rolle,
                      &m.oenskedeTimer,
                      &m.tildelteTimer) == 6) {

            if (m.id > max_id) {
                max_id = m.id;
            }
                      }

        fclose(fil);
    }

    // Tildeler automatisk det næste ID
    ny.id = max_id + 1;

    printf("Medarbejderens ID: %d\n", ny.id);

    printf("Indtast navn: ");
    scanf("%49s", ny.navn);

    printf("Indtast alder: ");
    scanf("%d", &ny.alder);


    do {
        printf("\n======= Vælg rolle =======\n");
        printf("1. Rengøring\n");
        printf("2. Kok\n");
        printf("3. Tjener\n");
        printf("4. Opvasker\n");
        printf("Indtast valg: ");
        scanf("%d", &rolle_valg);

        switch (rolle_valg) {
            case 1:
                strcpy(ny.rolle, "Rengøring");
                break;

            case 2:
                strcpy(ny.rolle, "Kok");
                break;

            case 3:
                strcpy(ny.rolle, "Tjener");
                break;

            case 4:
                strcpy(ny.rolle, "Opvasker");
                break;

            default:
                printf("Ugyldig rolle. Prøv igen.\n");
                break;
        }

    } while (rolle_valg < 1 || rolle_valg > 4);

    printf("Indtast ønskede timer: ");
    scanf("%d", &ny.oenskedeTimer);

    ny.tildelteTimer = 0;

    opret_medarbejder(ny);

    printf("\nMedarbejderen er oprettet.\n");
}

void rediger_information() {
    medarbejder_t m;
    int id;
    int fundet = 0;
    int resultat;


    FILE *fil = fopen("../src/medarbejder.txt", "r");

    if (fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return;
    }

    FILE *temp = fopen("../src/midlertidig.txt", "w");

    if (temp == NULL) {
        printf("Den midlertidige fil kunne ikke åbnes.\n");
        fclose(fil);
        return;
    }

    printf("Indtast medarbejderens ID: \n");

    if (scanf("%d", &id) != 1) {
        fclose(fil);
        fclose(temp);
        remove("../src/midlertidig.txt");
        return;
    }


    while ((resultat = fscanf(fil, "%d %49s %d %29s %d %d",
                  &m.id,
                  m.navn,
                  &m.alder,
                  m.rolle,
                  &m.oenskedeTimer,
                  &m.tildelteTimer)) == 6) {


        if (m.id == id) {
            fundet = 1;
            printf("\n ======== Medarbejder redigering ========\n");
            printf("\n Navn: %s ", m.navn);
            printf("\n Nuværende ønskede timer: %d",
                   m.oenskedeTimer);

            printf("\n Indtast nye ønskede timer: ");

            if (scanf("%d", &m.oenskedeTimer) != 1 ||
                m.oenskedeTimer < 0) {

                fclose(fil);
                fclose(temp);
                remove("../src/midlertidig.txt");

                printf("Ugyldig indtastning.\n");
                return;
            }
        }


        fprintf(temp, "%d %s %d %s %d %d\n",
                m.id,
                m.navn,
                m.alder,
                m.rolle,
                m.oenskedeTimer,
                m.tildelteTimer);
    }


    int fejl = resultat != EOF ||
               ferror(fil) ||
               ferror(temp);


    fclose(fil);

    if (fclose(temp) != 0) {
        fejl = 1;
    }

    if (fejl) {
        remove("../src/midlertidig.txt");
        printf("Fejl ved filhåndtering.\n");
        return;
    }

    if (fundet == 1) {

        if (remove("../src/medarbejder.txt") == 0 &&
            rename("../src/midlertidig.txt", "../src/medarbejder.txt") == 0) {

            printf("\nMedarbejderen er opdateret.\n");
            } else {
                printf("Filen kunne ikke erstattes.\n");
            }

    } else {
        remove("../src/midlertidig.txt");
        printf("Medarbejderen blev ikke fundet.\n");
    }
}

void slet_medarbejder() {
    medarbejder_t m;
    int id;
    int fundet = 0;
    int resultat;

    printf("Indtast ID på den, der skal slettes: ");

    if (scanf("%d", &id) != 1) {
        return;
    }

    FILE *fil = fopen("../src/medarbejder.txt", "r");

    if (fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return;
    }

    FILE *temp = fopen("../src/midlertidig.txt", "w");

    if (temp == NULL) {
        printf("Den midlertidige fil kunne ikke åbnes.\n");
        fclose(fil);
        return;
    }

    while ((resultat = fscanf(fil, "%d %49s %d %29s %d %d",
                  &m.id,
                  m.navn,
                  &m.alder,
                  m.rolle,
                  &m.oenskedeTimer,
                  &m.tildelteTimer)) == 6) {

        if (m.id == id) {
            fundet = 1;
        } else {
            fprintf(temp, "%d %s %d %s %d %d\n",
                    m.id,
                    m.navn,
                    m.alder,
                    m.rolle,
                    m.oenskedeTimer,
                    m.tildelteTimer);
        }
                  }

    int fejl = resultat != EOF || ferror(fil) || ferror(temp);

    fclose(fil);

    if (fclose(temp) != 0) {
        fejl = 1;
    }

    if (fejl) {
        remove("../src/midlertidig.txt");
        printf("Fejl ved filhåndtering.\n");
        return;
    }

    if (fundet == 1) {
        if (remove("../src/medarbejder.txt") == 0 &&
            rename("../src/midlertidig.txt", "../src/medarbejder.txt") == 0) {

            printf("\nMedarbejderen er slettet.\n");
            } else {
                printf("Filen kunne ikke erstattes.\n");
            }

    } else {
        remove("../src/midlertidig.txt");
        printf("Medarbejderen blev ikke fundet.\n");
    }
}

