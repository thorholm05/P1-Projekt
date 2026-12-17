#include <stdio.h>
#include <errno.h>
#include "menu.h"
#include "schedule.h"
#include "../include/template.h"
#include <time.h>

void template_ny(void);
void onsker_du_at_bruge_template (void);

    // Finder mandagen i den valgte uge i 2027 ved at lægge
    // hele uger til mandag den 4. januar, som er starten på uge 1.
    struct tm forste_mandag(int uge_nr) {
        struct tm dato = {0};

        dato.tm_year = 2027 - 1900;
        dato.tm_mon = 0;
        dato.tm_mday = 4;
        dato.tm_isdst = -1;

        mktime(&dato);

        dato.tm_mday += (uge_nr - 1) * 7;

        mktime(&dato);

        return dato;
    }

// Opretter en uges faste restaurantvagter uden tildelte medarbejdere.
// Hvis en aktuel vagtplan findes, skal den først arkiveres,
// medmindre brugeren vælger at annullere.
void onsker_du_at_bruge_template(void) {
        int uge_nr;
        int vagt_id = 1;
        char dato_str[11];

        printf("Hvilket ugenummer ønsker du at oprette en template for? ");

        if (laes_tal(&uge_nr, 1, 52) == 0) {
            return;
        }

        // Undersøger, om der allerede findes en aktuel vagtplan.
        FILE *aktuel = fopen("../src/vagtplaner/vagter.txt", "r");

        if (aktuel != NULL) {
            int tegn = fgetc(aktuel);
            int fejl = ferror(aktuel);
            fclose(aktuel);

            if (fejl) {
                printf("Den aktuelle vagtplan kunne ikke læses.\n");
                return;
            }

            // En tom fil kan bruges direkte, men en eksisterende plan
            // skal arkiveres, før der oprettes en ny template.
            if (tegn != EOF) {
                int valg;

                printf("\nDer findes allerede en aktuel vagtplan.\n");
                printf("1. Gem den aktuelle vagtplan og opret ny template\n");
                printf("0. Annuller\n");
                printf("Indtast valg: ");

                if (laes_tal(&valg, 0, 1) == 0 || valg == 0) {
                    printf("Oprettelse af template annulleret.\n");
                    return;
                }

                // Fortsætter kun, hvis arkiveringen lykkes.
                if (gem_gammel_vagtplan() == 0) {
                    printf("Der blev ikke oprettet en ny template.\n");
                    return;
                }
            }
        } else if (errno != ENOENT) {
            printf("Den aktuelle vagtplan kunne ikke åbnes.\n");
            return;
        }

        struct tm dato = forste_mandag(uge_nr);

        FILE *fil = fopen("../src/vagtplaner/vagter.txt", "w");

        if (fil == NULL) {
            printf("Kunne ikke åbne filen.\n");
            return;
        }

        // Opretter 18 vagter pr. dag med forskellige vagtlængder (Case 4).
        // ID'et øges for hver vagt, og datoen flyttes én dag ad gangen.
        for (int i = 0; i < 7; i++) {

            strftime(dato_str, sizeof(dato_str), "%d-%m-%Y", &dato);

            // Kok: 6 vagter om dagen.
            fprintf(fil, "%d %s 09:00 %s 17:00 Kok 0 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 11:00 %s 20:00 Kok 0 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 12:00 %s 23:00 Kok 0 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 14:00 %s 22:00 Kok 0 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 16:00 %s 23:00 Kok 0 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 17:00 %s 22:00 Kok 0 0\n",
                    vagt_id++, dato_str, dato_str);

            // Tjener: 6 vagter om dagen.
            fprintf(fil, "%d %s 11:00 %s 19:00 Tjener 0 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 12:00 %s 22:00 Tjener 0 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 14:00 %s 23:00 Tjener 0 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 15:00 %s 22:00 Tjener 0 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 17:00 %s 23:00 Tjener 0 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 18:00 %s 22:00 Tjener 0 0\n",
                    vagt_id++, dato_str, dato_str);

            // Opvasker: 3 vagter om dagen.
            fprintf(fil, "%d %s 12:00 %s 20:00 Opvasker 0 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 15:00 %s 23:00 Opvasker 0 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 18:00 %s 23:00 Opvasker 0 0\n",
                    vagt_id++, dato_str, dato_str);

            // Rengøring: 3 vagter om dagen.
            fprintf(fil, "%d %s 07:00 %s 11:00 Rengøring 0 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 08:00 %s 14:00 Rengøring 0 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 15:00 %s 19:00 Rengøring 0 0\n",
                    vagt_id++, dato_str, dato_str);

            dato.tm_mday++;
            mktime(&dato);
        }

        fclose(fil);

        printf("Vagtplan for uge %d er nu oprettet.\n", uge_nr);
    }

