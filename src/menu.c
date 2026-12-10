#include "menu.h"
#include <stdio.h>

#include "automatic_schedule.h"
#include "employee.h"
#include "types.h"
#include "schedule.h"
#include "greedy.h"
void hovedMenu(void) {
    int valg = -1;

    do {
        printf("\n=======Menu=======\n");
        printf("1. Vagtplan\n");
        printf("2. Medarbejder\n");
        printf("0. Afslut program\n");
        printf("Indtast valg: ");
        if (scanf("%d", &valg) != 1) {
            int tegn;

            // Fjerner ugyldige tegn fra inputbufferen
            while ((tegn = getchar()) != '\n' && tegn != EOF) {
            }

            if (tegn == EOF) {
                return;
            }

            valg = -1;
            printf("Ugyldig indtastning.\n");
            continue;
        }

        switch (valg) {
            case 1:
                vagtplanMenu();
                break;

            case 2:
                medarbejderMenu();
                break;

            case 0:
                printf("Programmet afsluttes\n");
                break;

            default:
                printf("Ugyldigt valg\n");
                break;
        }

    } while (valg != 0);
}

void vagtplanMenu(void) {
    int valg = -1;

    do {
        printf("\n======Vagtplan======\n");
        printf("1. Se gammel vagtplan\n");
        printf("2. Se aktuel vagtplan\n");
        printf("3. Opret automatisk vagtplan\n");
        printf("4. Rediger vagter\n");
        printf("0. Tilbage til hovedmenu\n");
        printf("Indtast valg: ");
        if (scanf("%d", &valg) != 1) {
            int tegn;

            // Fjerner ugyldige tegn fra inputbufferen
            while ((tegn = getchar()) != '\n' && tegn != EOF) {
            }

            if (tegn == EOF) {
                return;
            }

            valg = -1;
            printf("Ugyldig indtastning.\n");
            continue;
        }

        switch (valg) {
            case 1:
                // Vis gammel vagtplan
                break;

            case 2:
                information_om_vagter();
                break;

            case 3:
                // Algoritme til automatisk vagtplan
                automatisk_vagtplan();
                break;

            case 4: {
                int valg_rediger_vagt = -1;

                do {
                    printf("\n======Rediger vagter======\n");
                    printf("1. Opret vagt\n");
                    printf("2. Slet vagt\n");
                    printf("3. Tildel vagt\n");
                    printf("4. Fratag vagt\n");
                    printf("0. Tilbage til vagtplan\n");
                    printf("Indtast valg: ");
                    if (scanf("%d", &valg_rediger_vagt) != 1) {
                        int tegn;

                        // Fjerner ugyldige tegn fra inputbufferen
                        while ((tegn = getchar()) != '\n' && tegn != EOF) {
                        }

                        if (tegn == EOF) {
                            return;
                        }

                        valg_rediger_vagt = -1;
                        printf("Ugyldig indtastning.\n");
                        continue;
                    }

                    switch (valg_rediger_vagt) {
                        case 1:
                            opret_vagt();
                            break;

                        case 2:
                            slet_vagt();
                            break;

                        case 3:
                            tildel_vagt();
                            break;

                        case 4:
                            fratag_vagt();
                            break;

                        case 0:
                            break;

                        default:
                            printf("Ugyldigt valg\n");
                            break;
                    }

                } while (valg_rediger_vagt != 0);

                break;
            }

            case 0:
                break;

            default:
                printf("Ugyldigt valg\n");
                break;
        }

    } while (valg != 0);
}

void medarbejderMenu(void) {
    int valg = -1;

    do {
        printf("\n======Medarbejder=======\n");
        printf("1. Opret medarbejder\n");
        printf("2. Rediger medarbejder\n");
        printf("3. Information om medarbejdere\n");
        printf("0. Tilbage til hovedmenu\n");
        printf("Indtast valg: ");
        if (scanf("%d", &valg) != 1) {
            int tegn;

            // Fjerner ugyldige tegn fra inputbufferen
            while ((tegn = getchar()) != '\n' && tegn != EOF) {
            }

            if (tegn == EOF) {
                return;
            }

            valg = -1;
            printf("Ugyldig indtastning.\n");
            continue;
        }

        switch (valg) {
            case 1:
                indtast_info();
                break;

            case 2:
                rediger_medarbejder();
                break;

            case 3:
                information_om_medarbejdere();

                break;

            case 0:
                break;

            default:
                printf("Ugyldigt valg\n");
                break;
        }

    } while (valg != 0);
}

void rediger_medarbejder(void) {
    int rediger_valg;

    printf("\n======= Rediger medarbejder =======\n");
    printf("1. Rediger information\n");
    printf("2. Slet medarbejder\n");
    printf("0. Tilbage\n");
    printf("Indtast valg: ");

    if (scanf("%d", &rediger_valg) != 1) {
        int tegn;

        while ((tegn = getchar()) != '\n' && tegn != EOF) {
        }

        printf("Ugyldig indtastning.\n");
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
            printf("Ugyldigt valg\n");
            break;
    }
}
