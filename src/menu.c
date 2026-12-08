#include <stdio.h>
#include "menu.h"
#include "employee.h"
#include "types.h"
#include "schedule.h"

void hovedMenu(void) {
    int valg;

    do {
        printf("\n=======Menu=======\n");
        printf("1. Vagtplan\n");
        printf("2. Medarbejder\n");
        printf("0. Afslut program\n");
        printf("Indtast valg: ");
        scanf("%d", &valg);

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
    int valg;

    do {
        printf("\n======Vagtplan======\n");
        printf("1. Se gammel vagtplan\n");
        printf("2. Se aktuel vagtplan\n");
        printf("3. Offentliggør vagtplan\n");
        printf("4. Autogenerer vagtplan\n");
        printf("5. Opret vagt\n");
        printf("6. Slet vagt\n");
        printf("0. Tilbage til hovedmenu\n");
        printf("Indtast valg: ");
        scanf("%d", &valg);

        switch (valg) {
            case 1:
                break;

            case 2:
                break;

            case 3:
                break;

            case 4:
                break;

            case 5:
                opret_vagt();
                break;

            case 6:
                break;

            case 0:
                break;

            default:
                printf("Ugyldigt valg\n");
                break;
        }

    } while (valg != 0);
}

void medarbejderMenu(void) {
    int valg;

    do {
        printf("\n======Medarbejder=======\n");
        printf("1. Opret medarbejder\n");
        printf("2. Rediger medarbejder\n");
        printf("3. Information om medarbejdere\n");
        printf("0. Tilbage til hovedmenu\n");
        printf("Indtast valg: ");
        scanf("%d", &valg);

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
