#include <stdio.h>
#include <errno.h>
#include "menu.h"
#include <limits.h>
#include <string.h>
#include "employee.h"
#include "types.h"
#include "file_handler.h"

// Navne gemmes som ét ord i medarbejderfilen.
// Tillader bogstaver, danske og andre latinske accenttegn,
// samt bindestreg og apostrof mellem bogstaver.
int laes_navn(char navn[50]) {
    char linje[50];
    int resultat;

    while ((resultat = scanf("%49s", linje)) != EOF) {
        if (ryd_input() == 1 && resultat == 1) {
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

// Viser medarbejdernes oplysninger ved at læse én medarbejder
// ad gangen fra medarbejderfilen.
void information_om_medarbejdere(void) {
    medarbejder_t m;

    FILE *fil = fopen("../src/medarbejder.txt", "r");

    if (fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return;
    }

    printf("\n======= Medarbejder =======\n");

    while (fscanf(fil, "%d %49s %d %29s %d %d %lf",
                  &m.id,
                  m.navn,
                  &m.alder,
                  m.rolle,
                  &m.oenskedeTimer,
                  &m.tildelteTimer,
                  &m.afvigelse) == 7) {

        printf("\nID: %d\n", m.id);
        printf("Navn: %s\n", m.navn);
        printf("Alder: %d\n", m.alder);
        printf("Rolle: %s\n", m.rolle);
        printf("Ønskede timer: %d\n", m.oenskedeTimer);
        printf("Tildelte timer: %d\n", m.tildelteTimer);
        printf("Afvigelse: %.2f\n", m.afvigelse);
        printf("\n==========================\n");
    }

    fclose(fil);
}

// Indlæser og validerer oplysninger om en ny medarbejder.
// ID'et findes ud fra det største eksisterende ID, og den nye
// medarbejder starter uden tildelte timer eller historisk afvigelse.
void indtast_info(void) {
    medarbejder_t ny;
    medarbejder_t m;
    int rolle_valg;
    int max_id = 0;
    int resultat;

    FILE *fil = fopen("../src/medarbejder.txt", "r");

    if (fil != NULL) {

        while ((resultat = fscanf(fil, "%d %49s %d %29s %d %d %lf",
                                  &m.id,
                                  m.navn,
                                  &m.alder,
                                  m.rolle,
                                  &m.oenskedeTimer,
                                  &m.tildelteTimer,
                                  &m.afvigelse)) == 7) {

            if (m.id > max_id) {
                max_id = m.id;
            }
        }

        if (resultat != EOF || ferror(fil)) {
            printf("Fejl i medarbejderfilen.\n");
            fclose(fil);
            return;
        }

        fclose(fil);
    }

    ny.id = max_id + 1;

    printf("Medarbejderens ID: %d\n", ny.id);

    printf("Indtast navn: ");
    if (laes_navn(ny.navn) == 0) {
        return;
    }

    printf("Indtast alder: ");
    if (laes_tal(&ny.alder, 1, 120) == 0) {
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

    printf("Indtast ønskede timer: ");

    if (laes_tal(&ny.oenskedeTimer, 0, 168) == 0) {
        return;
    }

    ny.tildelteTimer = 0;
    ny.afvigelse = 0.0;

    opret_medarbejder(ny);

    printf("\nMedarbejderen er oprettet.\n");
}

// Ændrer de ønskede arbejdstimer for medarbejderen med det valgte ID.
// Alle medarbejdere skrives til en midlertidig fil, men kun den
// valgte medarbejders ønskede timer ændres.
void rediger_information() {
    medarbejder_t m;
    int id;
    int fundet = 0;
    int resultat;

    FILE *fil = fopen("../src/medarbejder.txt", "r");

    if (fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return;
    }

    FILE *temp = fopen("../src/midlertidig.txt", "w");

    if (temp == NULL) {
        printf("Den midlertidige fil kunne ikke åbnes.\n");
        fclose(fil);
        return;
    }

    printf("Indtast medarbejderens ID: \n");

    if (laes_tal(&id, 1, INT_MAX) == 0) {
        fclose(fil);
        fclose(temp);
        remove("../src/midlertidig.txt");
        return;
    }

    while ((resultat = fscanf(fil, "%d %49s %d %29s %d %d %lf",
                              &m.id,
                              m.navn,
                              &m.alder,
                              m.rolle,
                              &m.oenskedeTimer,
                              &m.tildelteTimer,
                              &m.afvigelse)) == 7) {

        if (m.id == id) {
            fundet = 1;

            printf("\n ======== Medarbejder redigering ========\n");
            printf("\n Navn: %s ", m.navn);
            printf("\n Nuværende ønskede timer: %d",
                   m.oenskedeTimer);

            printf("\n Indtast nye ønskede timer: ");

            if (laes_tal(&m.oenskedeTimer, 0, 168) == 0) {

                fclose(fil);
                fclose(temp);
                remove("../src/midlertidig.txt");

                return;
            }
        }

        fprintf(temp, "%d %s %d %s %d %d %.2lf\n",
                m.id,
                m.navn,
                m.alder,
                m.rolle,
                m.oenskedeTimer,
                m.tildelteTimer,
                m.afvigelse);
    }

    int fejl = resultat != EOF ||
               ferror(fil) ||
               ferror(temp);

    fclose(fil);

    if (fclose(temp) != 0) {
        fejl = 1;
    }

    if (fejl) {
        remove("../src/midlertidig.txt");
        printf("Fejl ved filhåndtering.\n");
        return;
    }

    if (fundet == 1) {

        if (remove("../src/medarbejder.txt") == 0 &&
            rename("../src/midlertidig.txt",
                   "../src/medarbejder.txt") == 0) {

            printf("\nMedarbejderen er opdateret.\n");

        } else {
            printf("Filen kunne ikke erstattes.\n");
        }

    } else {
        remove("../src/midlertidig.txt");
        printf("Medarbejderen blev ikke fundet.\n");
    }
}

// Sletter medarbejderen med det valgte ID, hvis vedkommende
// ikke har vagter i den aktuelle vagtplan.
// De øvrige medarbejdere bevares i en midlertidig fil.
void slet_medarbejder() {
    medarbejder_t m;
    int id;
    int fundet = 0;
    int resultat;

    printf("Indtast ID på den, der skal slettes: ");

    if (laes_tal(&id, 1, INT_MAX) == 0) {
        return;
    }

    // Kontrollerer den aktuelle vagtplan inden medarbejderen slettes.
    // Bruger vagternes ID frem for tildelteTimer, da timer kan være nulstillet.
    FILE *vagtfil = fopen("../src/vagtplaner/vagter.txt", "r");

    if (vagtfil != NULL) {
        vagt_t v = {0};
        int vagt_resultat;

        while ((vagt_resultat = laes_vagt(vagtfil, &v)) == 1) {
            if (v.medarbejder_id == id) {
                fclose(vagtfil);
                printf("Medarbejderen har stadig tildelte vagter.\n");
                printf("Fratag medarbejderen vagterne, før vedkommende slettes.\n");
                return;
            }
        }

        int fejl = vagt_resultat != EOF || ferror(vagtfil);
        fclose(vagtfil);

        if (fejl) {
            printf("Vagtplanen kunne ikke læses. Medarbejderen slettes ikke.\n");
            return;
        }
    } else if (errno != ENOENT) {
        printf("Vagtplanen kunne ikke åbnes. Medarbejderen slettes ikke.\n");
        return;
    }

    FILE *fil = fopen("../src/medarbejder.txt", "r");

    if (fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return;
    }

    FILE *temp = fopen("../src/midlertidig.txt", "w");

    if (temp == NULL) {
        printf("Den midlertidige fil kunne ikke åbnes.\n");
        fclose(fil);
        return;
    }

    while ((resultat = fscanf(fil, "%d %49s %d %29s %d %d %lf",
                              &m.id,
                              m.navn,
                              &m.alder,
                              m.rolle,
                              &m.oenskedeTimer,
                              &m.tildelteTimer,
                              &m.afvigelse)) == 7) {

        if (m.id == id) {
            fundet = 1;
        } else {

            fprintf(temp, "%d %s %d %s %d %d %.2lf\n",
                    m.id,
                    m.navn,
                    m.alder,
                    m.rolle,
                    m.oenskedeTimer,
                    m.tildelteTimer,
                    m.afvigelse);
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
        remove("../src/midlertidig.txt");
        printf("Fejl ved filhåndtering.\n");
        return;
    }

    if (fundet == 1) {

        if (remove("../src/medarbejder.txt") == 0 &&
            rename("../src/midlertidig.txt",
                   "../src/medarbejder.txt") == 0) {

            printf("\nMedarbejderen er slettet.\n");

        } else {
            printf("Filen kunne ikke erstattes.\n");
        }

    } else {
        remove("../src/midlertidig.txt");
        printf("Medarbejderen blev ikke fundet.\n");
    }
}


// Nulstiller alle medarbejderes tildelte timer i tekstfilen,
// men bevarer ønskede timer og historisk afvigelse.
// Returnerer 1 ved succes og 0 ved fejl.
int nulstil_tildelte_timer(void) {
    medarbejder_t m;
    int resultat;

    FILE *medarbejder_file = fopen("../src/medarbejder.txt", "r");

    if (medarbejder_file == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return 0;
    }

    FILE *temp = fopen("../src/temp_fil.txt", "w");

    if (temp == NULL) {
        printf("Den midlertidige fil kunne ikke åbnes.\n");
        fclose(medarbejder_file);
        return 0;
    }

    while ((resultat = fscanf(medarbejder_file,
            "%d %49s %d %29s %d %d %lf",
            &m.id,
            m.navn,
            &m.alder,
            m.rolle,
            &m.oenskedeTimer,
            &m.tildelteTimer,
            &m.afvigelse)) == 7) {

        m.tildelteTimer = 0;

        fprintf(temp, "%d %s %d %s %d %d %.2lf\n",
                m.id,
                m.navn,
                m.alder,
                m.rolle,
                m.oenskedeTimer,
                m.tildelteTimer,
                m.afvigelse);
            }


    int fejl = resultat != EOF ||
               ferror(medarbejder_file) ||
               ferror(temp);

    fclose(medarbejder_file);

    if (fclose(temp) != 0) {
        fejl = 1;
    }

    if (fejl) {
        remove("../src/temp_fil.txt");
        printf("Fejl ved filhåndtering.\n");
        return 0;
    }

    // Beholder originalen som backup, mens den nye fil sættes på plads.
    // Dette virker også på Windows, hvor rename ikke overskriver filer.
    FILE *backup = fopen("../src/medarbejder_backup.txt", "r");

    if (backup != NULL) {
        fclose(backup);
        remove("../src/temp_fil.txt");
        printf("Der findes allerede en medarbejderbackup. Kontrollér filen.\n");
        return 0;
    }

    if (errno != ENOENT) {
        remove("../src/temp_fil.txt");
        printf("Backupfilen kunne ikke kontrolleres.\n");
        return 0;
    }

    if (rename("../src/medarbejder.txt",
               "../src/medarbejder_backup.txt") != 0) {
        remove("../src/temp_fil.txt");
        printf("Medarbejderfilen kunne ikke sikkerhedskopieres.\n");
        return 0;
    }

    if (rename("../src/temp_fil.txt", "../src/medarbejder.txt") != 0) {
        if (rename("../src/medarbejder_backup.txt",
                   "../src/medarbejder.txt") != 0) {
            printf("Gendan medarbejder_backup.txt manuelt.\n");
        }
        printf("Filen kunne ikke erstattes.\n");
        return 0;
    }

    if (remove("../src/medarbejder_backup.txt") != 0) {
        printf("Backupfilen kunne ikke slettes.\n");
        return 0;
    }

    printf("Alle tildelte timer er nulstillet.\n");
    return 1;
}
