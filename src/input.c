#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <errno.h>
#include "input.h"

// Læser hele linjen, så ugyldige tegn ikke bliver i inputbufferen.
int laes_inputlinje(char linje[], int stoerrelse) {
    if (fgets(linje, stoerrelse, stdin) == NULL) {
        return 0;
    }

    int laengde = strlen(linje);

    if (laengde > 0 && linje[laengde - 1] == '\n') {
        linje[laengde - 1] = '\0';
    } else if (!feof(stdin)) {
        int tegn;
        while ((tegn = getchar()) != '\n' && tegn != EOF) {
        }
        return -1;
    }

    return 1;
}

// Accepterer kun et helt tal inden for det angivne interval.
int laes_tal(int *tal, int min, int max) {
    char linje[256];
    char *slut;
    long vaerdi;
    int resultat;

    while ((resultat = laes_inputlinje(linje, sizeof(linje))) != 0) {
        if (resultat == 1) {
            errno = 0;
            vaerdi = strtol(linje, &slut, 10);

            if (slut != linje && errno == 0) {
                while (isspace((unsigned char)*slut)) {
                    slut++;
                }

                if (*slut == '\0' && vaerdi >= min && vaerdi <= max) {
                    *tal = (int)vaerdi;
                    return 1;
                }
            }
        }

        printf("Ugyldigt input. Indtast et helt tal mellem %d og %d: ",
               min, max);
    }

    return 0;
}

// Navne gemmes som ét ord i medarbejderfilen.
// Tillader bogstaver, danske og andre latinske accenttegn,
// samt bindestreg og apostrof mellem bogstaver.
int laes_navn(char navn[50]) {
    char linje[256];
    int resultat;

    while ((resultat = laes_inputlinje(linje, sizeof(linje))) != 0) {
        if (resultat == 1 && strlen(linje) > 0 && strlen(linje) < 50) {
            int gyldigt = 1;
            int sidste_bogstav = 0;

            for (int i = 0; linje[i] != '\0'; i++) {
                unsigned char tegn = (unsigned char)linje[i];
                unsigned char naeste = (unsigned char)linje[i + 1];

                if ((tegn >= 'A' && tegn <= 'Z') ||
                    (tegn >= 'a' && tegn <= 'z')) {
                    sidste_bogstav = 1;
                } else if (tegn == 0xC3 && naeste >= 0x80 &&
                           naeste <= 0xBF && naeste != 0x97 &&
                           naeste != 0xB7) {
                    // UTF-8 bogstaver som æ, ø, å og é.
                    sidste_bogstav = 1;
                    i++;
                } else if ((tegn == '-' || tegn == '\'') &&
                           sidste_bogstav == 1) {
                    sidste_bogstav = 0;
                } else {
                    gyldigt = 0;
                    break;
                }
            }

            if (gyldigt == 1 && sidste_bogstav == 1) {
                strcpy(navn, linje);
                return 1;
            }
        }

        printf("Ugyldigt navn. Indtast ét navn med højst 49 bytes: ");
    }

    return 0;
}

// Kontrollerer formatet DD-MM-YYYY og at datoen findes.
int laes_dato(int *dag, int *maaned, int *aar) {
    char linje[256];
    int d, m, a;
    int resultat;
    int dage_pr_maaned[] = {31, 28, 31, 30, 31, 30,
                           31, 31, 30, 31, 30, 31};

    while ((resultat = laes_inputlinje(linje, sizeof(linje))) != 0) {
        if (resultat == 1 && strlen(linje) == 10 &&
            linje[2] == '-' && linje[5] == '-') {
            int gyldigt = 1;

            for (int i = 0; i < 10; i++) {
                if (i != 2 && i != 5 &&
                    !isdigit((unsigned char)linje[i])) {
                    gyldigt = 0;
                }
            }

            if (gyldigt == 1 &&
                sscanf(linje, "%2d-%2d-%4d", &d, &m, &a) == 3 &&
                a >= 1900 && m >= 1 && m <= 12) {

                // Februar har 29 dage i skudår.
                dage_pr_maaned[1] = 28;
                if (a % 400 == 0 || (a % 4 == 0 && a % 100 != 0)) {
                    dage_pr_maaned[1] = 29;
                }

                if (d >= 1 && d <= dage_pr_maaned[m - 1]) {
                    *dag = d;
                    *maaned = m;
                    *aar = a;
                    return 1;
                }
            }
        }

        printf("Ugyldig dato. Indtast dato (DD-MM-YYYY): ");
    }

    return 0;
}

// Kontrollerer formatet HH:MM og at tidspunktet findes.
int laes_tid(int *time, int *minut) {
    char linje[256];
    int t, m;
    int resultat;

    while ((resultat = laes_inputlinje(linje, sizeof(linje))) != 0) {
        if (resultat == 1 && strlen(linje) == 5 && linje[2] == ':' &&
            isdigit((unsigned char)linje[0]) &&
            isdigit((unsigned char)linje[1]) &&
            isdigit((unsigned char)linje[3]) &&
            isdigit((unsigned char)linje[4]) &&
            sscanf(linje, "%2d:%2d", &t, &m) == 2 &&
            t >= 0 && t <= 23 && m >= 0 && m <= 59) {

            *time = t;
            *minut = m;
            return 1;
        }

        printf("Ugyldigt tidspunkt. Indtast tid (HH:MM): ");
    }

    return 0;
}
