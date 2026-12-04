#include <stdio.h>

void vagtplanMenu(void);
void medarbejderMenu(void);

int main(void) {
    int valg;

    do {
        printf("\nMenu\n");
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

    return 0;
}

void vagtplanMenu(void) {
    int valg;

    do {
        printf("\nVagtplan\n");
        printf("1. Se gammel vagtplan\n");
        printf("2. Se aktuel vagtplan\n");
        printf("3. Offentliggør vagtplan\n");
        printf("4. Autogenerer vagtplan\n");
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
        printf("\nMedarbejder\n");
        printf("1. Opret medarbejder\n");
        printf("2. Rediger medarbejder\n");
        printf("3. Information om medarbejdere\n");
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

            case 0:
                break;

            default:
                printf("Ugyldigt valg\n");
                break;
        }

    } while (valg != 0);
}