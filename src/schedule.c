#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "schedule.h"
#include "types.h"
#include "file_handler.h"
#include "constraints.h"


// Sammenligner  fro to vagter
static int sammenlign_dato(const vagt_t *v1, const vagt_t *v2) {
    if (v1->start.tm_year != v2->start.tm_year)
        return v1->start.tm_year - v2->start.tm_year;
    if (v1->start.tm_mon != v2->start.tm_mon)
        return v1->start.tm_mon - v2->start.tm_mon;
    return v1->start.tm_mday - v2->start.tm_mday;
}

// Sorterer efter dato, rolle og starttidspunkt
static int sammenlign_vagter(const void *a, const void *b) {
    const vagt_t *v1 = a;
    const vagt_t *v2 = b;

    int dato = sammenlign_dato(v1, v2);
    if (dato != 0)
        return dato;

    int rolle = strcmp(v1->rolle, v2->rolle);
    if (rolle != 0)
        return rolle;

    if (v1->start.tm_hour != v2->start.tm_hour)
        return v1->start.tm_hour - v2->start.tm_hour;
    return v1->start.tm_min - v2->start.tm_min;
}

// Udskriver den aktuelle vagtplan
void information_om_vagter(void) {
    vagt_t v = {0};
    vagt_t vagter[1000];
    int antal = 0;
    int ledige = 0;
    int tildelte = 0;
    int resultat;

    FILE *fil = fopen("../src/vagtplaner/vagter.txt", "r");
    if (fil == NULL) {
        printf("\nDer er ingen tilgængelig vagtplan.\n");
        return;
    }

    // Indlæser alle vagter i et array
    while ((resultat = fscanf(fil,
                "%d %d-%d-%d %d:%d %d-%d-%d %d:%d %29s %d",
                &v.id,
                &v.start.tm_mday,
                &v.start.tm_mon,
                &v.start.tm_year,
                &v.start.tm_hour,
                &v.start.tm_min,
                &v.slut.tm_mday,
                &v.slut.tm_mon,
                &v.slut.tm_year,
                &v.slut.tm_hour,
                &v.slut.tm_min,
                v.rolle,
                &v.medarbejder_id)) == 13) {
        if (antal >= 1000) {
            printf("\nFor mange vagter.\n");
            fclose(fil);
            return;
        }
        vagter[antal++] = v;
    }

    if (resultat != EOF || ferror(fil)) {
        printf("\nFejl ved læsning af vagtplanen.\n");
        fclose(fil);
        return;
    }
    fclose(fil);

    qsort(vagter, antal, sizeof(vagt_t), sammenlign_vagter);

    printf("\n========== AKTUEL VAGTPLAN ==========\n");

    for (int i = 0; i < antal; i++) {
        v = vagter[i];
        int ny_dato = i == 0 || sammenlign_dato(&v, &vagter[i-1]) != 0;

        if (ny_dato) {
            printf("\n========== %02d-%02d-%04d ==========\n",
                   v.start.tm_mday, v.start.tm_mon, v.start.tm_year);
        }

        if (ny_dato || strcmp(v.rolle, vagter[i-1].rolle) != 0) {
            printf("\n--------------- %s ---------------\n", v.rolle);
        }

        printf("ID: %-4d %02d:%02d - %02d:%02d ",
               v.id, v.start.tm_hour, v.start.tm_min,
               v.slut.tm_hour, v.slut.tm_min);

        if (v.start.tm_mday != v.slut.tm_mday ||
            v.start.tm_mon != v.slut.tm_mon ||
            v.start.tm_year != v.slut.tm_year) {
            printf("(%02d-%02d-%04d) ",
                   v.slut.tm_mday, v.slut.tm_mon, v.slut.tm_year);
        }

        if (v.medarbejder_id == 0) {
            printf("LEDIG\n");
            ledige++;
        } else {
            printf("Medarbejder ID: %d\n", v.medarbejder_id);
            tildelte++;
        }
    }

    printf("\n=====================================\n");
    printf("Antal vagter:    %d\n", antal);
    printf("Ledige vagter:   %d\n", ledige);
    printf("Tildelte vagter: %d\n", tildelte);
    onsker_du_at_gemme();
}


// Opretter en ny vagt
void opret_vagt(void) {
    vagt_t ny = {0};
    vagt_t v = {0};

    int rolle_valg;
    int max_id = 0;
    int resultat;

    FILE *fil = fopen("../src/vagtplaner/vagter.txt", "r");

    if (fil != NULL) {

        while ((resultat = fscanf(fil,
                    "%d %d-%d-%d %d:%d %d-%d-%d %d:%d %29s %d",
                    &v.id,
                    &v.start.tm_mday,
                    &v.start.tm_mon,
                    &v.start.tm_year,
                    &v.start.tm_hour,
                    &v.start.tm_min,
                    &v.slut.tm_mday,
                    &v.slut.tm_mon,
                    &v.slut.tm_year,
                    &v.slut.tm_hour,
                    &v.slut.tm_min,
                    v.rolle,
                    &v.medarbejder_id)) == 13) {

            if (v.id > max_id) {
                max_id = v.id;
            }
        }

        int fejl = resultat != EOF || ferror(fil);

        fclose(fil);

        if (fejl) {
            printf("Fejl ved læsning af vagter.\n");
            return;
        }
    }

    // Tildeler automatisk et ID
    ny.id = max_id + 1;

    printf("\n========== OPRET VAGT ==========\n");

    printf("Vagtens ID: %d\n", ny.id);

    printf("Indtast startdato (DD-MM-YYYY): ");

    if (scanf("%d-%d-%d",
              &ny.start.tm_mday,
              &ny.start.tm_mon,
              &ny.start.tm_year) != 3) {
        return;
    }

    printf("Indtast starttid (HH:MM): ");

    if (scanf("%d:%d",
              &ny.start.tm_hour,
              &ny.start.tm_min) != 2) {
        return;
    }

    printf("Indtast slutdato (DD-MM-YYYY): ");

    if (scanf("%d-%d-%d",
              &ny.slut.tm_mday,
              &ny.slut.tm_mon,
              &ny.slut.tm_year) != 3) {
        return;
    }

    printf("Indtast sluttid (HH:MM): ");

    if (scanf("%d:%d",
              &ny.slut.tm_hour,
              &ny.slut.tm_min) != 2) {
        return;
    }

    // Tilpasser datoerne til struct tm
    ny.start.tm_mon -= 1;
    ny.start.tm_year -= 1900;

    ny.slut.tm_mon -= 1;
    ny.slut.tm_year -= 1900;

    ny.start.tm_isdst = -1;
    ny.slut.tm_isdst = -1;

    time_t starttid = mktime(&ny.start);
    time_t sluttid = mktime(&ny.slut);

    if (starttid == (time_t)-1 ||
        sluttid == (time_t)-1 ||
        sluttid <= starttid) {

        printf("Ugyldigt start- eller sluttidspunkt.\n");
        return;
    }

    do {
        printf("\n======= Vælg rolle =======\n");
        printf("1. Rengøring\n");
        printf("2. Kok\n");
        printf("3. Tjener\n");
        printf("4. Opvasker\n");
        printf("Indtast valg: ");

        if (scanf("%d", &rolle_valg) != 1) {
            return;
        }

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

    // Vagten oprettes uden en medarbejder
    ny.medarbejder_id = 0;

    // Gemmer vagten i tekstfilen
    opret_vagter(ny);

    printf("\nVagten er oprettet.\n");

    // Viser den opdaterede vagtplan
    information_om_vagter();
}


// Sletter en eksisterende vagt
void slet_vagt(void) {
    vagt_t v = {0};

    int id;
    int fundet = 0;
    int resultat;

    printf("Indtast ID på vagten, der skal slettes: ");

    if (scanf("%d", &id) != 1) {
        return;
    }

    FILE *fil = fopen("../src/vagtplaner/vagter.txt", "r");

    if (fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return;
    }

    FILE *temp = fopen("../src/vagtplaner/midlertidige_vagter.txt", "w");

    if (temp == NULL) {
        printf("Den midlertidige fil kunne ikke åbnes.\n");
        fclose(fil);
        return;
    }

    while ((resultat = fscanf(fil,
                "%d %d-%d-%d %d:%d %d-%d-%d %d:%d %29s %d",
                &v.id,
                &v.start.tm_mday,
                &v.start.tm_mon,
                &v.start.tm_year,
                &v.start.tm_hour,
                &v.start.tm_min,
                &v.slut.tm_mday,
                &v.slut.tm_mon,
                &v.slut.tm_year,
                &v.slut.tm_hour,
                &v.slut.tm_min,
                v.rolle,
                &v.medarbejder_id)) == 13) {

        if (v.id == id) {
            fundet = 1;
        } else {

            fprintf(temp,
                    "%d %02d-%02d-%04d %02d:%02d "
                    "%02d-%02d-%04d %02d:%02d %s %d\n",
                    v.id,
                    v.start.tm_mday,
                    v.start.tm_mon,
                    v.start.tm_year,
                    v.start.tm_hour,
                    v.start.tm_min,
                    v.slut.tm_mday,
                    v.slut.tm_mon,
                    v.slut.tm_year,
                    v.slut.tm_hour,
                    v.slut.tm_min,
                    v.rolle,
                    v.medarbejder_id);
        }
    }

    int fejl = resultat != EOF ||
               ferror(fil) ||
               ferror(temp);

    fclose(fil);

    if (fclose(temp) != 0) {
        fejl = 1;
    }

    if (fejl) {
        remove("../src/vagtplaner/midlertidige_vagter.txt");
        printf("Fejl ved filhåndtering.\n");
        return;
    }

    if (fundet == 1) {

        if (remove("../src/vagtplaner/vagter.txt") == 0 &&
            rename("../src/vagtplaner/midlertidige_vagter.txt",
                   "../src/vagtplaner/vagter.txt") == 0) {

            printf("\nVagten er slettet.\n");

            information_om_vagter();

                   } else {
                       printf("Filen kunne ikke erstattes.\n");
                   }

    } else {
        remove("../src/vagtplaner/midlertidige_vagter.txt");
        printf("Vagten blev ikke fundet.\n");
    }
}


// Viser medarbejdere med den rolle, som vagten kræver
static int vis_mulige_medarbejdere(int vagt_id) {
    vagt_t v = {0};
    medarbejder_t m;
    int fundet = 0;
    int antal = 0;
    int resultat;

    FILE *fil = fopen("../src/vagtplaner/vagter.txt", "r");
    if (fil == NULL) {
        printf("Vagtfilen kunne ikke åbnes.\n");
        return 0;
    }

    while ((resultat = fscanf(fil,
                "%d %d-%d-%d %d:%d %d-%d-%d %d:%d %29s %d",
                &v.id,
                &v.start.tm_mday,
                &v.start.tm_mon,
                &v.start.tm_year,
                &v.start.tm_hour,
                &v.start.tm_min,
                &v.slut.tm_mday,
                &v.slut.tm_mon,
                &v.slut.tm_year,
                &v.slut.tm_hour,
                &v.slut.tm_min,
                v.rolle,
                &v.medarbejder_id)) == 13) {
        if (v.id == vagt_id) {
            fundet = 1;
            break;
        }
    }

    int fejl = ferror(fil) || (!fundet && resultat != EOF);
    fclose(fil);
    if (fejl) {
        printf("Fejl ved læsning af vagtplanen.\n");
        return 0;
    }
    if (!fundet) {
        printf("Vagten blev ikke fundet.\n");
        return 0;
    }
    if (v.medarbejder_id != 0) {
        printf("Vagten er allerede tildelt.\n");
        return 0;
    }

    FILE *medarbejderfil = fopen("../src/medarbejder.txt", "r");
    if (medarbejderfil == NULL) {
        printf("Medarbejderfilen kunne ikke åbnes.\n");
        return 0;
    }

    printf("\n======= MULIGE MEDARBEJDERE =======\n");
    printf("Påkrævet rolle: %s\n\n", v.rolle);
    printf("%-5s %-20s %-15s\n", "ID", "Navn", "Rolle");

    while ((resultat = fscanf(medarbejderfil,
                  "%d %49s %d %29s %d %d",
                  &m.id, m.navn, &m.alder, m.rolle,
                  &m.oenskedeTimer, &m.tildelteTimer)) == 6) {
        if (m.id > 0 && strcmp(v.rolle, m.rolle) == 0) {
            printf("%-5d %-20s %-15s\n", m.id, m.navn, m.rolle);
            antal++;
        }
    }
    fejl = resultat != EOF || ferror(medarbejderfil);
    fclose(medarbejderfil);
    if (fejl) {
        printf("Fejl ved læsning af medarbejderfilen.\n");
        return 0;
    }
    printf("\nAntal mulige medarbejdere: %d\n", antal);
    if (antal == 0)
        printf("Ingen medarbejdere har den rigtige rolle.\n");
    return antal;
}


// Tildeler en vagt til en medarbejder
void tildel_vagt(void) {
    vagt_t v = {0};
    medarbejder_t m;

    int vagt_id;
    int medarbejder_id;
    int medarbejder_fundet = 0;
    int fundet = 0;
    int resultat;

    printf("Indtast vagtens ID: ");

    if (scanf("%d", &vagt_id) != 1) {
        return;
    }

    if (vis_mulige_medarbejdere(vagt_id) == 0) {
        return;
    }

    printf("Indtast medarbejderens ID: ");

    if (scanf("%d", &medarbejder_id) != 1 ||
        medarbejder_id <= 0) {
        return;
    }

    FILE *medarbejderfil =
        fopen("../src/medarbejder.txt", "r");

    if (medarbejderfil == NULL) {
        printf("Medarbejderfilen kunne ikke åbnes.\n");
        return;
    }

    // Undersøger om medarbejderen eksisterer
    while (fscanf(medarbejderfil,
                  "%d %49s %d %29s %d %d",
                  &m.id,
                  m.navn,
                  &m.alder,
                  m.rolle,
                  &m.oenskedeTimer,
                  &m.tildelteTimer) == 6) {

        if (m.id == medarbejder_id) {
            medarbejder_fundet = 1;
            break;
        }
    }

    fclose(medarbejderfil);

    if (medarbejder_fundet == 0) {
        printf("Medarbejderen blev ikke fundet.\n");
        return;
    }

    // Indlæser alle vagter til kontrol af constraints
    vagt_t vagter[MAX_VAGTER];
    int antal_vagter = indlaes_vagter(vagter, MAX_VAGTER);

    if (antal_vagter == -1) {
        return;
    }

    int vagt_index = -1;

    for (int i = 0; i < antal_vagter; i++) {
        if (vagter[i].id == vagt_id) {
            vagt_index = i;
            break;
        }
    }

    if (vagt_index == -1) {
        printf("Vagten blev ikke fundet.\n");
        return;
    }

    if (vagter[vagt_index].medarbejder_id != 0) {
        printf("Vagten er allerede tildelt.\n");
        return;
    }

    // Kontrollerer rolle, overlap og hviletid i constraints.c
    if (kan_tildeles(m, vagter[vagt_index],
                     vagter, antal_vagter) == 0) {
        printf("Medarbejderen kan ikke tildeles vagten.\n");
        return;
    }

    FILE *fil = fopen("../src/vagtplaner/vagter.txt", "r");

    if (fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return;
    }

    FILE *temp = fopen("../src/vagtplaner/midlertidige_vagter.txt", "w");

    if (temp == NULL) {
        printf("Den midlertidige fil kunne ikke åbnes.\n");
        fclose(fil);
        return;
    }

    while ((resultat = fscanf(fil,
                "%d %d-%d-%d %d:%d %d-%d-%d %d:%d %29s %d",
                &v.id,
                &v.start.tm_mday,
                &v.start.tm_mon,
                &v.start.tm_year,
                &v.start.tm_hour,
                &v.start.tm_min,
                &v.slut.tm_mday,
                &v.slut.tm_mon,
                &v.slut.tm_year,
                &v.slut.tm_hour,
                &v.slut.tm_min,
                v.rolle,
                &v.medarbejder_id)) == 13) {

        if (v.id == vagt_id) {

            if (v.medarbejder_id != 0) {
                printf("Vagten er allerede tildelt.\n");

                fclose(fil);
                fclose(temp);
                remove("../src/vagtplaner/midlertidige_vagter.txt");
                return;
            }

            fundet = 1;

            v.medarbejder_id = medarbejder_id;
        }

        fprintf(temp,
                "%d %02d-%02d-%04d %02d:%02d "
                "%02d-%02d-%04d %02d:%02d %s %d\n",
                v.id,
                v.start.tm_mday,
                v.start.tm_mon,
                v.start.tm_year,
                v.start.tm_hour,
                v.start.tm_min,
                v.slut.tm_mday,
                v.slut.tm_mon,
                v.slut.tm_year,
                v.slut.tm_hour,
                v.slut.tm_min,
                v.rolle,
                v.medarbejder_id);
    }

    int fejl = resultat != EOF ||
               ferror(fil) ||
               ferror(temp);

    fclose(fil);

    if (fclose(temp) != 0) {
        fejl = 1;
    }

    if (fejl) {
        remove("../src/vagtplaner/midlertidige_vagter.txt");
        printf("Fejl ved filhåndtering.\n");
        return;
    }

    if (fundet == 1) {

        if (remove("../src/vagtplaner/vagter.txt") == 0 &&
            rename("../src/vagtplaner/midlertidige_vagter.txt",
                   "../src/vagtplaner/vagter.txt") == 0) {

            printf("\nVagten er tildelt %s.\n", m.navn);

            information_om_vagter();

        } else {
            printf("Filen kunne ikke erstattes.\n");
        }

    } else {
        remove("../src/vagtplaner/midlertidige_vagter.txt");
        printf("Vagten blev ikke fundet.\n");
    }
}


// Fjerner en medarbejder fra en vagt
void fratag_vagt(void) {
    vagt_t v = {0};

    int id;
    int fundet = 0;
    int resultat;

    printf("Indtast vagtens ID: ");

    if (scanf("%d", &id) != 1) {
        return;
    }

    FILE *fil = fopen("../src/vagtplaner/vagter.txt", "r");

    if (fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return;
    }

    FILE *temp = fopen("../src/vagtplaner/midlertidige_vagter.txt", "w");

    if (temp == NULL) {
        printf("Den midlertidige fil kunne ikke åbnes.\n");
        fclose(fil);
        return;
    }

    while ((resultat = fscanf(fil,
                "%d %d-%d-%d %d:%d %d-%d-%d %d:%d %29s %d",
                &v.id,
                &v.start.tm_mday,
                &v.start.tm_mon,
                &v.start.tm_year,
                &v.start.tm_hour,
                &v.start.tm_min,
                &v.slut.tm_mday,
                &v.slut.tm_mon,
                &v.slut.tm_year,
                &v.slut.tm_hour,
                &v.slut.tm_min,
                v.rolle,
                &v.medarbejder_id)) == 13) {

        if (v.id == id) {

            if (v.medarbejder_id == 0) {
                printf("Vagten er allerede ledig.\n");

                fclose(fil);
                fclose(temp);
                remove("../src/vagtplaner/midlertidige_vagter.txt");
                return;
            }

            fundet = 1;

            // Gør vagten ledig igen
            v.medarbejder_id = 0;
        }

        fprintf(temp,
                "%d %02d-%02d-%04d %02d:%02d "
                "%02d-%02d-%04d %02d:%02d %s %d\n",
                v.id,
                v.start.tm_mday,
                v.start.tm_mon,
                v.start.tm_year,
                v.start.tm_hour,
                v.start.tm_min,
                v.slut.tm_mday,
                v.slut.tm_mon,
                v.slut.tm_year,
                v.slut.tm_hour,
                v.slut.tm_min,
                v.rolle,
                v.medarbejder_id);
    }

    int fejl = resultat != EOF ||
               ferror(fil) ||
               ferror(temp);

    fclose(fil);

    if (fclose(temp) != 0) {
        fejl = 1;
    }

    if (fejl) {
        remove("../src/vagtplaner/midlertidige_vagter.txt");
        printf("Fejl ved filhåndtering.\n");
        return;
    }

    if (fundet == 1) {

        if (remove("../src/vagtplaner/vagter.txt") == 0 &&
            rename("../src/vagtplaner/midlertidige_vagter.txt",
                   "../src/vagtplaner/vagter.txt") == 0) {

            printf("\nMedarbejderen er fjernet fra vagten.\n");

            information_om_vagter();

        } else {
            printf("Filen kunne ikke erstattes.\n");
        }

    } else {
        remove("../src/vagtplaner/midlertidige_vagter.txt");
        printf("Vagten blev ikke fundet.\n");
    }
}

void indtast_uge_nr (void) {
    char fil [200];
    int uge_nr;

    printf("\nHvilket uge nummer skal vagtplanen gemmes under?\n");
    printf("Indtast uge nummer: ");
    scanf("%d", &uge_nr);


    snprintf(fil, sizeof(fil),
        "../src/vagtplaner/gammel_vagtplan_%d.txt",uge_nr);

    rename("../src/vagtplaner/gammel_vagtplan.txt", fil);
}

void gem_gammel_vagtplan(void) {
    FILE *vagter;
    FILE *gammel_vagtplan;
    char linje[1000];
    int fejl = 0;

    // Åbner den aktuelle vagtplan
    vagter = fopen("../src/vagtplaner/vagter.txt", "r");

    if (vagter == NULL) {
        printf("\nKunne ikke finde vagtplanen.\n");
        return;
    }

    // Åbner eller opretter filen til gamle vagtplaner
    gammel_vagtplan = fopen(
        "../src/vagtplaner/gammel_vagtplan.txt", "a");

    if (gammel_vagtplan == NULL) {
        printf("\nKunne ikke åbne gammel vagtplan.\n");
        fclose(vagter);
        return;
    }

    // Kopierer den aktuelle vagtplan
    while (fgets(linje, sizeof(linje), vagter) != NULL) {
        if (fprintf(gammel_vagtplan, "%s", linje) < 0) {
            fejl = 1;
            break;
        }
    }

    // Kontrollerer for læsefejl
    if (ferror(vagter)) {
        fejl = 1;
    }

    // Lukker begge filer
    fclose(vagter);

    if (fclose(gammel_vagtplan) != 0) {
        fejl = 1;
    }

    // Beholder den aktuelle vagtplan ved fejl
    if (fejl) {
        printf("\nFejl ved kopiering af vagtplanen.\n");
        return;
    }

    // Sletter den aktuelle vagtplan
    if (remove("../src/vagtplaner/vagter.txt") != 0) {
        printf("\nVagtplanen er gemt, men kunne ikke slettes.\n");
        return;
    }
    indtast_uge_nr();
    printf("\nDen gamle vagtplan er nu gemt.\n");
}

void onsker_du_at_gemme(void) {
    int valg = -1;

    do {
        printf("\n===== Du har nu følgende valgmuligheder =====\n");
        printf("\n ----- Ønsker du at gemme vagtplanen -----\n");
        printf("1. Ja, slet aktuel vagtplan og gem under 'gamle vagtplan'\n" );
        printf("2. Nej, beholde den aktuelle vagtplan\n");
        printf("Indtast valg: ");
        if (scanf("%d", &valg) != 1) {
            int tegn;

            while ((tegn = getchar()) != '\n' && tegn != EOF) {
            }
            if (tegn == EOF) {
                return;
            }
            valg = -1;
            printf("\nUgyldig indtastning.\n");
            continue;
        }
        switch (valg) {
            case 1:
                gem_gammel_vagtplan();
                valg = 0;
                break;

            case 2:
                valg = 0;
                break;

            case 0:
                break;

            default:
                printf("\nUgyldigt valg\n");
                break;
        }
    }
    while (valg != 0);
}

void vis_gammel_vagtplan(void) {
    vagt_t v = {0};
    vagt_t vagter[1000];
    int antal = 0;
    int ledige = 0;
    int tildelte = 0;
    int resultat;
    int valgt_uge_nr;
    char fil_navn [200];

    printf("Hvilket uge nummer vil du gerne have vist?\n");
    printf("Indtast uge nummer: ");
    scanf("%d", &valgt_uge_nr);

    snprintf(fil_navn, sizeof(fil_navn),
     "../src/vagtplaner/gammel_vagtplan_%d.txt",valgt_uge_nr);


    FILE *fil = fopen(fil_navn, "r");
    if (fil == NULL) {
        printf("\nDer er ingen tilgængelig vagtplan.\n");
        return;
    }

    // Indlæser alle vagter i et array
    while ((resultat = fscanf(fil,
                "%d %d-%d-%d %d:%d %d-%d-%d %d:%d %29s %d",
                &v.id,
                &v.start.tm_mday,
                &v.start.tm_mon,
                &v.start.tm_year,
                &v.start.tm_hour,
                &v.start.tm_min,
                &v.slut.tm_mday,
                &v.slut.tm_mon,
                &v.slut.tm_year,
                &v.slut.tm_hour,
                &v.slut.tm_min,
                v.rolle,
                &v.medarbejder_id)) == 13) {
        if (antal >= 1000) {
            printf("\nFor mange vagter.\n");

            return;
        }
        vagter[antal++] = v;
    }
    fclose(fil);

    qsort(vagter, antal, sizeof(vagt_t), sammenlign_vagter);

        for (int i = 0; i < antal; i++) {
            v = vagter[i];
            int ny_dato = i == 0 || sammenlign_dato(&v, &vagter[i-1]) != 0;

            if (ny_dato) {
                printf("\n========== %02d-%02d-%04d ==========\n",
                       v.start.tm_mday, v.start.tm_mon, v.start.tm_year);
            }

            if (ny_dato || strcmp(v.rolle, vagter[i-1].rolle) != 0) {
                printf("\n--------------- %s ---------------\n", v.rolle);
            }

            printf("ID: %-4d %02d:%02d - %02d:%02d ",
                   v.id, v.start.tm_hour, v.start.tm_min,
                   v.slut.tm_hour, v.slut.tm_min);

            if (v.start.tm_mday != v.slut.tm_mday ||
                v.start.tm_mon != v.slut.tm_mon ||
                v.start.tm_year != v.slut.tm_year) {
                printf("(%02d-%02d-%04d) ",
                       v.slut.tm_mday, v.slut.tm_mon, v.slut.tm_year);
                }

            if (v.medarbejder_id == 0) {
                printf("LEDIG\n");
                ledige++;
            } else {
                printf("Medarbejder ID: %d\n", v.medarbejder_id);
                tildelte++;
            }
        }

        printf("\n=====================================\n");
        printf("Antal vagter:    %d\n", antal);
        printf("Ledige vagter:   %d\n", ledige);
        printf("Tildelte vagter: %d\n", tildelte);


                }
