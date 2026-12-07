#include <stdio.h>
#include "employee.h"
#include "types.h"
#include "file_handler.h"
#include <string.h>

void rediger_medarbejder() {
    int rediger_valg;
    switch (rediger_valg) {
        case 1:
            rediger_information();
            break;

        case 2:
            slet_medarbejder();
            break;

        case 0:
            break;
    }
}

void information_om_medarbejdere(void) {
    medarbejder_t m;

    FILE *fil = fopen("medarbejder.txt", "r");

    if (fil == NULL) {
        printf("Filen kunne ikke aabnes.\n");
        return;
    }

    while (fscanf(fil, "%d %49s %d %29s %d %d",
                  &m.id,
                  m.navn,
                  &m.alder,
                  m.rolle,
                  &m.oenskedeTimer,
                  &m.tildelteTimer) == 6) {
        printf("\n======= Medarbejder =======\n");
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

    FILE *fil = fopen("medarbejder.txt", "r");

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

}
void slet_medarbejder() {

}
void vaelg_information() {

}

