#include <stdio.h>
#include "menu.h"
#include <ctype.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "schedule.h"
#include "types.h"
#include "file_handler.h"
#include "constraints.h"


// Kontrollerer formatet DD-MM-YYYY og at datoen findes.
int laes_dato(int *dag, int *maaned, int *aar) {
    char linje[11];
    int d, m, a;
    int resultat;
    int dage_pr_maaned[] = {31, 28, 31, 30, 31, 30,
                           31, 31, 30, 31, 30, 31};

    while ((resultat = scanf("%10s", linje)) != EOF) {
        if (ryd_input() == 1 && resultat == 1 && strlen(linje) == 10 &&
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
    char linje[6];
    int t, m;
    int resultat;

    while ((resultat = scanf("%5s", linje)) != EOF) {
        if (ryd_input() == 1 && resultat == 1 && strlen(linje) == 5 && linje[2] == ':' &&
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
    while ((resultat = laes_vagt(fil, &v)) == 1) {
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

        if (v.minimumsalder == 18) {
            printf("[18+] ");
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

        while ((resultat = laes_vagt(fil, &v)) == 1) {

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

    if (laes_dato(&ny.start.tm_mday,
                  &ny.start.tm_mon,
                  &ny.start.tm_year) == 0) {
        return;
    }

    printf("Indtast starttid (HH:MM): ");

    if (laes_tid(&ny.start.tm_hour,
                 &ny.start.tm_min) == 0) {
        return;
    }

    printf("Indtast slutdato (DD-MM-YYYY): ");

    if (laes_dato(&ny.slut.tm_mday,
                  &ny.slut.tm_mon,
                  &ny.slut.tm_year) == 0) {
        return;
    }

    printf("Indtast sluttid (HH:MM): ");

    if (laes_tid(&ny.slut.tm_hour,
                 &ny.slut.tm_min) == 0) {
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

        if (laes_tal(&rolle_valg, 1, 4) == 0) {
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

    do {
        printf("Minimumsalder (0 = ingen alderskrav, 18 = 18+): ");
        if (laes_tal(&ny.minimumsalder, 0, 18) == 0) {
            return;
        }

        if (ny.minimumsalder != 0 && ny.minimumsalder != 18) {
            printf("Vælg enten 0 eller 18.\n");
        }
    } while (ny.minimumsalder != 0 && ny.minimumsalder != 18);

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

    if (laes_tal(&id, 1, INT_MAX) == 0) {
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

    while ((resultat = laes_vagt(fil, &v)) == 1) {

        if (v.id == id) {
            fundet = 1;
        } else {

            fprintf(temp,
                    "%d %02d-%02d-%04d %02d:%02d "
                    "%02d-%02d-%04d %02d:%02d %s %d %d\n",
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
                    v.medarbejder_id,
                    v.minimumsalder);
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


// Viser medarbejdere, der opfylder vagtens rolle- og alderskrav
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

    while ((resultat = laes_vagt(fil, &v)) == 1) {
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
    printf("Påkrævet rolle: %s\n", v.rolle);
    printf("Minimumsalder: %d\n\n", v.minimumsalder);
    printf("%-5s %-20s %-15s\n", "ID", "Navn", "Rolle");

    while ((resultat = fscanf(medarbejderfil,
                  "%d %49s %d %29s %d %d",
                  &m.id, m.navn, &m.alder, m.rolle,
                  &m.oenskedeTimer, &m.tildelteTimer)) == 6) {
        if (m.id > 0 && korrekt_rolle(m, v) == 1 &&
            korrekt_alder(m, v) == 1) {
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
        printf("Ingen medarbejdere opfylder rolle- og alderskravene.\n");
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

    if (laes_tal(&vagt_id, 1, INT_MAX) == 0) {
        return;
    }

    if (vis_mulige_medarbejdere(vagt_id) == 0) {
        return;
    }

    printf("Indtast medarbejderens ID: ");

    if (laes_tal(&medarbejder_id, 1, INT_MAX) == 0) {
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

    // Kontrollerer rolle, alder, overlap og hviletid i constraints.c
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

    while ((resultat = laes_vagt(fil, &v)) == 1) {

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
                "%02d-%02d-%04d %02d:%02d %s %d %d\n",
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
                v.medarbejder_id,
                v.minimumsalder);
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

    if (laes_tal(&id, 1, INT_MAX) == 0) {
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

    while ((resultat = laes_vagt(fil, &v)) == 1) {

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
                "%02d-%02d-%04d %02d:%02d %s %d %d\n",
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
                v.medarbejder_id,
                v.minimumsalder);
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

int indtast_uge_nr(void) {
    int uge_nr;

    printf("\nHvilket ugenummer skal vagtplanen gemmes under?\n");
    printf("Indtast ugenummer: ");

    if (laes_tal(&uge_nr, 1, 53) == 0) {
        return 0;
    }

    return uge_nr;
}

void gem_gammel_vagtplan(void) {
    char fil[200];
    int uge_nr = indtast_uge_nr();

    if (uge_nr == 0) {
        return;
    }

    snprintf(fil, sizeof(fil),
             "../src/vagtplaner/gammel_vagtplan_%d.txt", uge_nr);

    // Undgår at overskrive en tidligere vagtplan.
    FILE *gammel = fopen(fil, "r");
    if (gammel != NULL) {
        fclose(gammel);
        printf("Der findes allerede en vagtplan for denne uge.\n");
        return;
    }

    // Flytter den aktuelle vagtplan til det valgte ugenummer.
    if (rename("../src/vagtplaner/vagter.txt", fil) != 0) {
        printf("Vagtplanen kunne ikke gemmes.\n");
        return;
    }

    printf("\nDen gamle vagtplan er nu gemt.\n");
}

void onsker_du_at_gemme(void) {
    int valg = -1;

    do {
        printf("\n===== Du har nu følgende valgmuligheder =====\n");
        printf("\n ----- Ønsker du at gemme vagtplanen -----\n");
        printf("1. Ja, slet aktuel vagtplan og gem under 'gamle vagtplan'\n" );
        printf("2. Nej, beholde den aktuelle vagtplan\n");
        printf("0. Tilbage\n");
        printf("Indtast valg: ");
        if (laes_tal(&valg, 0, 2) == 0) {
            return;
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
    if (laes_tal(&valgt_uge_nr, 1, 53) == 0) {
        return;
    }

    snprintf(fil_navn, sizeof(fil_navn),
     "../src/vagtplaner/gammel_vagtplan_%d.txt",valgt_uge_nr);


    FILE *fil = fopen(fil_navn, "r");
    if (fil == NULL) {
        printf("\nDer er ingen tilgængelig vagtplan.\n");
        return;
    }

    // Indlæser alle vagter i et array
    while ((resultat = laes_vagt(fil, &v)) == 1) {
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

            if (v.minimumsalder == 18) {
                printf("[18+] ");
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
