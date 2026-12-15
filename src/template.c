#include <stdio.h>
#include "../include/template.h"
#include <time.h>

void template_ny(void);
void fcopy (void);
void onsker_du_at_bruge_template (void);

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

void onsker_du_at_bruge_template(void) {
        int uge_nr;
        int vagt_id = 1;
        char dato_str[11];

        printf("Hvilket ugenummer ønsker du at oprette en template for? ");

        if (scanf("%d", &uge_nr) != 1 || uge_nr < 1 || uge_nr > 52) {
            printf("Ugyldigt ugenummer.\n");
            return;
        }

        struct tm dato = forste_mandag(uge_nr);

        FILE *fil = fopen("../src/vagtplaner/vagter.txt", "w");

        if (fil == NULL) {
            printf("Kunne ikke åbne filen.\n");
            return;
        }

        for (int i = 0; i < 7; i++) {

            strftime(dato_str, sizeof(dato_str), "%d-%m-%Y", &dato);

            fprintf(fil, "%d %s 12:00 %s 23:00 Kok 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 12:00 %s 23:00 Kok 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 12:00 %s 23:00 Kok 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 14:00 %s 23:00 Tjener 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 14:00 %s 23:00 Tjener 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 14:00 %s 23:00 Opvasker 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 08:00 %s 12:00 Rengøring 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 08:00 %s 12:00 Rengøring 0\n",
                    vagt_id++, dato_str, dato_str);

            fprintf(fil, "%d %s 14:00 %s 23:00 Tjener 0\n",
                    vagt_id++, dato_str, dato_str);

            dato.tm_mday++;
            mktime(&dato);
        }

        fclose(fil);

        printf("Vagtplan for uge %d er nu oprettet.\n", uge_nr);
    }



// void fcopy(void) {
//         FILE *original = fopen("Tempplate.txt", "r");
//         FILE *kopi = fopen("vagter.txt", "w");
//
//         if (original == NULL || kopi == NULL) {
//             printf("Fejl ved åbning af fil.\n");
//             if (original != NULL) fclose(original);
//             if (kopi != NULL) fclose(kopi);
//             return;
//         }
//
//         int tegn;
//
//         while ((tegn = fgetc(original)) != EOF) {
//             fputc(tegn, kopi);
//         }
//
//         fclose(original);
//         fclose(kopi);
// }

