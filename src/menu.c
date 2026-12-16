#include "menu.h"
#include <stdio.h>

#include "automatic_schedule.h"
#include "employee.h"
#include "types.h"
#include "schedule.h"
#include "greedy.h"
#include "template.h"
// Fjerner resten af linjen efter scanf.
// Returnerer 0, hvis der er ekstra tegn ud over mellemrum.
int ryd_input(void) {
    int tegn;
    int gyldigt = 1;

    while ((tegn = getchar()) != '\n' && tegn != EOF) {
        if (tegn != ' ' && tegn != '\t' && tegn != '\r') {
            gyldigt = 0;
        }
    }

    return gyldigt;
}

// Læser et helt tal inden for det angivne interval.
int laes_tal(int *tal, int min, int max) {
    int vaerdi;
    int resultat;
    int gyldigt;

    do {
        // Begrænser antal tegn, så meget store tal ikke giver overflow.
        resultat = scanf("%9d", &vaerdi);

        if (resultat == EOF) {
            return 0;
        }

        gyldigt = ryd_input();

        if (resultat == 1 && gyldigt == 1 &&
            vaerdi >= min && vaerdi <= max) {
            *tal = vaerdi;
            return 1;
        }

        printf("Ugyldigt input. Indtast et tal mellem %d og %d: ",
               min, max);
    } while (1);
}

// Viser hovedmenuen, indtil brugeren vælger at afslutte programmet.
void hovedMenu(void) {
    int valg = -1;

    do {
        printf("\n=======Menu=======\n");
        printf("1. Vagtplan\n");
        printf("2. Medarbejder\n");
        printf("0. Afslut program\n");
        printf("Indtast valg: ");
        if (laes_tal(&valg, 0, 2) == 0) {
            return;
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

// Styrer visning, oprettelse og redigering af vagtplaner.
// Automatisk planlægning køres kun ved det tilhørende menuvalg.
void vagtplanMenu(void) {
    int valg = -1;

    do {
        printf("\n======Vagtplan======\n");
        printf("1. Se gammel vagtplan\n");
        printf("2. Se aktuel vagtplan\n");
        printf("3. Hent template\n");
        printf("4. Opret automatisk vagtplan\n");
        printf("5. Rediger vagter\n");
        printf("0. Tilbage til hovedmenu\n");
        printf("Indtast valg: ");
        if (laes_tal(&valg, 0, 5) == 0) {
            return;
        }

        switch (valg) {
            case 1:
            vis_gammel_vagtplan();
                break;

            case 2:
                information_om_vagter();
                break;

            case 3:
                onsker_du_at_bruge_template();
                break;

            case 4:
                // Algoritme til automatisk vagtplan
                automatisk_vagtplan();
                break;

            case 5: {
                int valg_rediger_vagt = -1;

                do {
                    printf("\n======Rediger vagter======\n");
                    printf("1. Opret vagt\n");
                    printf("2. Slet vagt\n");
                    printf("3. Tildel vagt\n");
                    printf("4. Fratag vagt\n");
                    printf("0. Tilbage til vagtplan\n");
                    printf("Indtast valg: ");
                    if (laes_tal(&valg_rediger_vagt, 0, 4) == 0) {
                        return;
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

// Samler menupunkterne til håndtering af medarbejderoplysninger.
void medarbejderMenu(void) {
    int valg = -1;

    do {
        printf("\n======Medarbejder=======\n");
        printf("1. Opret medarbejder\n");
        printf("2. Rediger medarbejder\n");
        printf("3. Information om medarbejdere\n");
        printf("4. Nulstil tildelte timer\n");
        printf("0. Tilbage til hovedmenu\n");
        printf("Indtast valg: ");
        if (laes_tal(&valg, 0, 4) == 0) {
            return;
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

            case 4:
                nulstil_tildelte_timer();

                break;


            case 0:
                break;

            default:
                printf("Ugyldigt valg\n");
                break;
        }

    } while (valg != 0);
}

// Lader brugeren vælge mellem at redigere en medarbejders
// ønskede timer og at slette en medarbejder.
void rediger_medarbejder(void) {
    int rediger_valg;

    printf("\n======= Rediger medarbejder =======\n");
    printf("1. Rediger information\n");
    printf("2. Slet medarbejder\n");
    printf("0. Tilbage\n");
    printf("Indtast valg: ");

    if (laes_tal(&rediger_valg, 0, 2) == 0) {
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
