#include <stdio.h>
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

    FILE *fil = fopen("medarbejder.txt", "r");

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

    printf("Indtast ID: ");
    if (scanf("%d", &ny.id) != 1) return;

    printf("Indtast navn: ");
    if (scanf("%49s", ny.navn) != 1) return;

    printf("Indtast alder: ");
    if (scanf("%d", &ny.alder) != 1) return;

    printf("Indtast rolle: ");
    if (scanf("%29s", ny.rolle) != 1) return;

    printf("Indtast ønskede timer: ");
    if (scanf("%d", &ny.oenskedeTimer) != 1) return;

    ny.tildelteTimer = 0;

    opret_medarbejder(ny);
}

void rediger_information() {
    medarbejder_t m;
    int id;
    int fundet = 0;
    int resultat;


    FILE *fil = fopen("medarbejder.txt", "r");

    if (fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return;
    }

    FILE *temp = fopen("midlertidig.txt", "w");

    if (temp == NULL) {
        printf("Den midlertidige fil kunne ikke åbnes.\n");
        fclose(fil);
        return;
    }

    printf("Indtast medarbejderens ID: \n");

    if (scanf("%d", &id) != 1) {
        fclose(fil);
        fclose(temp);
        remove("midlertidig.txt");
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
                remove("midlertidig.txt");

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
        remove("midlertidig.txt");
        printf("Fejl ved filhåndtering.\n");
        return;
    }

    if (fundet == 1) {
        if (rename("midlertidig.txt", "medarbejder.txt") == 0) {
            printf("\n Medarbejderen er opdateret.\n");
        } else {
            printf("Filen kunne ikke erstattes.\n");
        }
    } else {
        remove("midlertidig.txt");
        printf("Medarbejderen blev ikke fundet.\n");
    }
}

void slet_medarbejder() {

}

void vaelg_information() {

}