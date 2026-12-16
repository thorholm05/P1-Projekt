#include <stdio.h>
#include <errno.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "schedule.h"
#include "types.h"
#include "file_handler.h"
#include "constraints.h"
#include "menu.h"
#include "template.h"


// Sammenligner fra to vagter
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

    medarbejder_t m_arr[MAX_MEDARBEJDER];

    int antal_medarbejdere = indlaes_medarbejdere(m_arr);

    if (antal_medarbejdere < 0) {
        return;
    }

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

        if (v.medarbejder_id == 0) {
            printf("LEDIG\n");
            ledige++;
        } else {
            strcpy(v.medarbejder_navn, "Ukendt");
            for (int j = 0; j < antal_medarbejdere; j++) {
                if (v.medarbejder_id == m_arr[j].id) {
                    strcpy(v.medarbejder_navn, m_arr[j].navn);

                    break;
                }
            }
            printf("Medarbejder ID: %d  Medarbejder Navn: %s\n", v.medarbejder_id, v.medarbejder_navn);
            tildelte++;
        }
    }

    printf("\n=====================================\n");
    printf("Antal vagter:    %d\n", antal);
    printf("Ledige vagter:   %d\n", ledige);
    printf("Tildelte vagter: %d\n", tildelte);
    onsker_du_at_gemme();
}

// Kontrollerer datoen, inden mktime kan normalisere den.
static int gyldig_dato(int dag, int maaned, int aar) {
    if (maaned < 1 || maaned > 12 || aar < 1 || aar > 9999) {
        return 0;
    }

    int dage[] = {31, 28, 31, 30, 31, 30,
                  31, 31, 30, 31, 30, 31};

    // Februar har 29 dage i skudår.
    if (aar % 400 == 0 ||
        (aar % 4 == 0 && aar % 100 != 0)) {
        dage[1] = 29;
    }

    return dag >= 1 && dag <= dage[maaned - 1];
}

// Kontrollerer, at klokkeslættet ligger mellem 00:00 og 23:59.
static int gyldig_tid(int timer, int minutter) {
    return timer >= 0 && timer <= 23 &&
           minutter >= 0 && minutter <= 59;
}

// Indlæser og validerer en dato i kalenderformat.
static int laes_dato(struct tm *dato) {
    int resultat = scanf("%2d-%2d-%4d",
                         &dato->tm_mday,
                         &dato->tm_mon,
                         &dato->tm_year);

    if (resultat == EOF) {
        return 0;
    }

    // Kontrollerer og fjerner resten af linjen, også ved ugyldigt input.
    int gyldigt_input = ryd_input();

    return resultat == 3 && gyldigt_input == 1 &&
           gyldig_dato(dato->tm_mday, dato->tm_mon, dato->tm_year);
}

// Indlæser og validerer et klokkeslæt.
static int laes_tid(struct tm *dato) {
    int resultat = scanf("%2d:%2d",
                         &dato->tm_hour,
                         &dato->tm_min);

    if (resultat == EOF) {
        return 0;
    }

    int gyldigt_input = ryd_input();

    return resultat == 2 && gyldigt_input == 1 &&
           gyldig_tid(dato->tm_hour, dato->tm_min);
}

// Opretter en ledig vagt med automatisk ID, gyldige tidspunkter,
// arbejdsrolle og alderskrav. Varigheden skal være positive hele timer.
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

    if (laes_dato(&ny.start) == 0) {
        printf("Ugyldig startdato.\n");
        return;
    }

    printf("Indtast starttid (HH:MM): ");

    if (laes_tid(&ny.start) == 0) {
        printf("Ugyldigt starttidspunkt.\n");
        return;
    }

    printf("Indtast slutdato (DD-MM-YYYY): ");

    if (laes_dato(&ny.slut) == 0) {
        printf("Ugyldig slutdato.\n");
        return;
    }

    printf("Indtast sluttid (HH:MM): ");

    if (laes_tid(&ny.slut) == 0) {
        printf("Ugyldigt sluttidspunkt.\n");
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

    // Vagter skal have en varighed på et helt antal timer.
    if ((long long)difftime(sluttid, starttid) % 3600 != 0) {
        printf("Vagtens varighed skal være et helt antal timer.\n");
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

    // Vælg om vagten kræver en medarbejder på mindst 18 år
    int aldersvalg;

    printf("\n======= Alderskrav =======\n");
    printf("0. Intet alderskrav\n");
    printf("1. Medarbejderen skal være 18+\n");
    printf("Indtast valg: ");

    if (laes_tal(&aldersvalg, 0, 1) == 0) {
        return;
    }

    if (aldersvalg == 1) {
        ny.minimumsalder = 18;
    } else {
        ny.minimumsalder = 0;
    }

    // Vagten oprettes uden en medarbejder
    ny.medarbejder_id = 0;

    // Gemmer vagten i tekstfilen
    opret_vagter(ny);

    printf("\nVagten er oprettet.\n");

    // Viser den opdaterede vagtplan
    information_om_vagter();
}


// Genberegner medarbejdernes timer ud fra den aktuelle vagtplan.
// Den historiske afvigelse ændres først, når vagtplanen arkiveres.
static int opdater_tildelte_timer(void) {
    vagt_t vagter[MAX_VAGTER];
    int antal_vagter = indlaes_vagter(vagter, MAX_VAGTER);

    if (antal_vagter < 0) {
        return 0;
    }

    medarbejder_t medarbejdere[MAX_MEDARBEJDER];
    int antal_medarbejdere = indlaes_medarbejdere(medarbejdere);

    if (antal_medarbejdere < 0) {
        return 0;
    }

    // Starter fra 0, så timerne ikke tælles flere gange.
    for (int i = 0; i < antal_medarbejdere; i++) {
        medarbejdere[i].tildelteTimer = 0;
    }

    for (int i = 0; i < antal_vagter; i++) {
        if (vagter[i].medarbejder_id == 0) {
            continue;
        }

        int index = -1;
        for (int j = 0; j < antal_medarbejdere; j++) {
            if (medarbejdere[j].id == vagter[i].medarbejder_id) {
                index = j;
                break;
            }
        }

        if (index == -1) {
            printf("Vagtplanen indeholder et ukendt medarbejder-ID.\n");
            return 0;
        }

        time_t start = mktime(&vagter[i].start);
        time_t slut = mktime(&vagter[i].slut);

        if (start == (time_t)-1 || slut == (time_t)-1 || slut <= start) {
            printf("Ugyldig vagtperiode.\n");
            return 0;
        }

        medarbejdere[index].tildelteTimer +=
            (int)(difftime(slut, start) / 3600);
    }

    // Skriver først til en midlertidig fil for at bevare originalen ved fejl.
    FILE *backup = fopen("../src/medarbejder_backup.txt", "r");
    if (backup != NULL) {
        fclose(backup);
        printf("Der findes allerede en medarbejderbackup. Kontrollér filen.\n");
        return 0;
    }

    if (errno != ENOENT) {
        printf("Backupfilen kunne ikke kontrolleres.\n");
        return 0;
    }

    FILE *temp = fopen("../src/medarbejder_timer_temp.txt", "w");
    if (temp == NULL) {
        printf("Den midlertidige medarbejderfil kunne ikke åbnes.\n");
        return 0;
    }

    for (int i = 0; i < antal_medarbejdere; i++) {
        fprintf(temp, "%d %s %d %s %d %d %.2lf\n",
                medarbejdere[i].id,
                medarbejdere[i].navn,
                medarbejdere[i].alder,
                medarbejdere[i].rolle,
                medarbejdere[i].oenskedeTimer,
                medarbejdere[i].tildelteTimer,
                medarbejdere[i].afvigelse);
    }

    int fejl = ferror(temp);
    if (fclose(temp) != 0 || fejl != 0) {
        remove("../src/medarbejder_timer_temp.txt");
        return 0;
    }

    // Beholder originalen som backup, også på Windows.
    if (rename("../src/medarbejder.txt",
               "../src/medarbejder_backup.txt") != 0) {
        remove("../src/medarbejder_timer_temp.txt");
        return 0;
    }

    if (rename("../src/medarbejder_timer_temp.txt",
               "../src/medarbejder.txt") != 0) {
        if (rename("../src/medarbejder_backup.txt",
                   "../src/medarbejder.txt") != 0) {
            printf("Gendan medarbejder_backup.txt manuelt.\n");
        }
        remove("../src/medarbejder_timer_temp.txt");
        return 0;
    }

    if (remove("../src/medarbejder_backup.txt") != 0) {
        printf("Den gamle medarbejderbackup kunne ikke fjernes.\n");
    }

    return 1;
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

            if (opdater_tildelte_timer() == 0) {
                printf("Vagtplanen er ændret, men medarbejdernes timer kunne ikke opdateres.\n");
                return;
            }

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
    printf("Påkrævet rolle: %s\n\n", v.rolle);
    printf("%-5s %-20s %-15s\n", "ID", "Navn", "Rolle");

    while ((resultat = fscanf(medarbejderfil,
                  "%d %49s %d %29s %d %d %lf",
                  &m.id, m.navn, &m.alder, m.rolle,
                  &m.oenskedeTimer, &m.tildelteTimer,
                  &m.afvigelse)) == 7) {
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
                  "%d %49s %d %29s %d %d %lf",
                  &m.id,
                  m.navn,
                  &m.alder,
                  m.rolle,
                  &m.oenskedeTimer,
                  &m.tildelteTimer,
                  &m.afvigelse) == 7) {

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

    vagt_t tidligere_vagter[MAX_VAGTER];
    int historik_fundet;
    int antal_tidligere = indlaes_tidligere_vagter(vagter, antal_vagter,
        tidligere_vagter, MAX_VAGTER, &historik_fundet);

    if (antal_tidligere < 0) {
        return;
    }

    // Kontrollerer alle constraints, også på tværs af uger.
    if (kan_tildeles(m, vagter[vagt_index], vagter, antal_vagter,
                     tidligere_vagter, antal_tidligere, historik_fundet) == 0) {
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

            if (opdater_tildelte_timer() == 0) {
                printf("Vagtplanen er ændret, men medarbejdernes timer kunne ikke opdateres.\n");
                return;
            }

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

            if (opdater_tildelte_timer() == 0) {
                printf("Vagtplanen er ændret, men medarbejdernes timer kunne ikke opdateres.\n");
                return;
            }

            information_om_vagter();

        } else {
            printf("Filen kunne ikke erstattes.\n");
        }

    } else {
        remove("../src/vagtplaner/midlertidige_vagter.txt");
        printf("Vagten blev ikke fundet.\n");
    }
}

// Gemmer vagtplanen efter det ISO-ugenummer, datoerne tilhører.
int gem_gammel_vagtplan(void) {
    vagt_t vagter[MAX_VAGTER];
    int antal = indlaes_vagter(vagter, MAX_VAGTER);
    if (antal <= 0) {
        printf("Ingen vagtplan at gemme.\n");
        return 0;
    }

    int aar, uge;
    if (!vagtplan_uge(vagter[0].start, &aar, &uge)) {
        return 0;
    }

    for (int i = 1; i < antal; i++) {
        int vagt_aar, vagt_uge;
        if (!vagtplan_uge(vagter[i].start, &vagt_aar, &vagt_uge) ||
            vagt_aar != aar || vagt_uge != uge) {
            printf("Vagtplanen skal omfatte én uge.\n");
            return 0;
        }
    }

    char filnavn[200];
    snprintf(filnavn, sizeof(filnavn),
             "../src/vagtplaner/gammel_vagtplan_%d.txt", uge);

    // Overskriver ikke en allerede gemt vagtplan.
    FILE *fil = aabn_gammel_vagtplan(uge);
    if (fil != NULL) {
        fclose(fil);
        printf("Der findes allerede en vagtplan for uge %d.\n", uge);
        return 0;
    }
    if (errno != ENOENT) {
        printf("Kunne ikke kontrollere den gamle vagtplan.\n");
        return 0;
    }

    // Beregner historikken ud fra den endelige vagtplan, ikke en mellemregning.
    medarbejder_t medarbejdere[MAX_MEDARBEJDER];
    int antal_medarbejdere = indlaes_medarbejdere(medarbejdere);
    if (antal_medarbejdere < 0) {
        return 0;
    }

    for (int i = 0; i < antal_medarbejdere; i++) {
        medarbejdere[i].tildelteTimer = 0;
    }

    for (int i = 0; i < antal; i++) {
        if (vagter[i].medarbejder_id == 0) {
            continue;
        }

        int index = -1;
        for (int j = 0; j < antal_medarbejdere; j++) {
            if (medarbejdere[j].id == vagter[i].medarbejder_id) {
                index = j;
                break;
            }
        }

        if (index == -1) {
            printf("Vagtplanen indeholder et ukendt medarbejder-ID.\n");
            return 0;
        }

        time_t start = mktime(&vagter[i].start);
        time_t slut = mktime(&vagter[i].slut);
        if (start == (time_t)-1 || slut == (time_t)-1 || slut <= start) {
            printf("Ugyldig vagtperiode.\n");
            return 0;
        }

        medarbejdere[index].tildelteTimer += (int)(difftime(slut, start) / 3600);
    }

    // Gemmer fortegnet afvigelse: negativ ved for få timer og positiv ved for mange.
    for (int i = 0; i < antal_medarbejdere; i++) {
        if (medarbejdere[i].oenskedeTimer > 0) {
            medarbejdere[i].afvigelse =
                ((double)medarbejdere[i].tildelteTimer - medarbejdere[i].oenskedeTimer)
                / medarbejdere[i].oenskedeTimer * 100;
        } else {
            medarbejdere[i].afvigelse = 0;
        }
    }

    // Bruger en midlertidig fil og backup, så en fejl ikke overskriver historikken.
    FILE *backup = fopen("../src/medarbejder_arkiv_backup.txt", "r");
    if (backup != NULL) {
        fclose(backup);
        printf("Der findes allerede en medarbejderbackup. Kontrollér filen.\n");
        return 0;
    }
    if (errno != ENOENT) {
        printf("Backupfilen kunne ikke kontrolleres.\n");
        return 0;
    }

    FILE *temp = fopen("../src/medarbejder_arkiv_temp.txt", "w");
    if (temp == NULL) {
        printf("Den midlertidige medarbejderfil kunne ikke åbnes.\n");
        return 0;
    }

    for (int i = 0; i < antal_medarbejdere; i++) {
        fprintf(temp, "%d %s %d %s %d %d %.2lf\n",
                medarbejdere[i].id,
                medarbejdere[i].navn,
                medarbejdere[i].alder,
                medarbejdere[i].rolle,
                medarbejdere[i].oenskedeTimer,
                medarbejdere[i].tildelteTimer,
                medarbejdere[i].afvigelse);
    }

    int fejl = ferror(temp);
    if (fclose(temp) != 0 || fejl != 0) {
        remove("../src/medarbejder_arkiv_temp.txt");
        printf("Fejl ved lagring af historik.\n");
        return 0;
    }

    if (rename("../src/medarbejder.txt",
               "../src/medarbejder_arkiv_backup.txt") != 0) {
        remove("../src/medarbejder_arkiv_temp.txt");
        printf("Medarbejderfilen kunne ikke sikkerhedskopieres.\n");
        return 0;
    }

    if (rename("../src/vagtplaner/vagter.txt", filnavn) != 0) {
        if (rename("../src/medarbejder_arkiv_backup.txt",
                   "../src/medarbejder.txt") != 0) {
            printf("Medarbejderfilen skal gendannes fra backup.\n");
        }
        remove("../src/medarbejder_arkiv_temp.txt");
        printf("Vagtplanen kunne ikke gemmes.\n");
        return 0;
    }

    if (rename("../src/medarbejder_arkiv_temp.txt",
               "../src/medarbejder.txt") != 0) {
        if (rename(filnavn, "../src/vagtplaner/vagter.txt") != 0) {
            printf("Vagtplanen kunne ikke gendannes automatisk.\n");
        }
        if (rename("../src/medarbejder_arkiv_backup.txt",
                   "../src/medarbejder.txt") != 0) {
            printf("Medarbejderfilen skal gendannes fra backup.\n");
        }
        remove("../src/medarbejder_arkiv_temp.txt");
        printf("Historikken kunne ikke gemmes.\n");
        return 0;
    }

    if (remove("../src/medarbejder_arkiv_backup.txt") != 0) {
        printf("Den gamle medarbejderbackup kunne ikke fjernes.\n");
    }

    printf("Vagtplanen for %d uge %d er gemt.\n", aar, uge);
    return 1;
}

// Giver brugeren mulighed for at arkivere den aktuelle vagtplan
// eller beholde den til videre redigering.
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

// Indlæser og viser en arkiveret vagtplan for det valgte ugenummer.
// Vagterne sorteres efter dato, rolle og starttid, og antallet af
// ledige og tildelte vagter vises til sidst.
void vis_gammel_vagtplan(void) {
    vagt_t v = {0};
    vagt_t vagter[1000];
    int antal = 0;
    int ledige = 0;
    int tildelte = 0;
    int resultat;
    int valgt_uge_nr;

    printf("Indtast ugenummer: ");
    if (laes_tal(&valgt_uge_nr, 1, 53) == 0) {
        return;
    }

    FILE *fil = aabn_gammel_vagtplan(valgt_uge_nr);
    if (fil == NULL) {
        printf("\nDer er ingen tilgængelig vagtplan.\n");
        return;
    }

    // Indlæser alle vagter i et array
    while ((resultat = laes_vagt(fil, &v)) == 1) {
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
