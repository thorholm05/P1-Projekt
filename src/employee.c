#include <stdio.h>
#include "employee.h"
#include "types.h"
#include "file_handler.h"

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
        printf("Oenskede timer: %d\n", m.oenskedeTimer);
        printf("Tildelte timer: %d\n", m.tildelteTimer);
        printf("\n==========================\n");
                  }

    fclose(fil);
}

void indtast_info(void) {
    medarbejder_t ny;

    printf("Indtast ID: ");
    scanf("%d", &ny.id);

    printf("Indtast navn: ");
    scanf("%49s", ny.navn);

    printf("Indtast alder: ");
    scanf("%d", &ny.alder);

    printf("Indtast rolle: ");
    scanf("%29s", ny.rolle);

    printf("Indtast oenskede timer: ");
    scanf("%d", &ny.oenskedeTimer);

    ny.tildelteTimer = 0;

    opret_medarbejder(ny);
}

void rediger_information() {

}
void slet_medarbejder() {

}
void vaelg_information() {

}

