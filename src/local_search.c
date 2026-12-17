#include <stdio.h>
#include <time.h>
#include "local_search.h"
#include "schedule.h"
#include "employee.h"
#include "file_handler.h"
#include "constraints.h"
#include "fairness.h"

// Finder medarbejderens indeks ud fra ID.
static int find_medarbejder_index(medarbejder_t m_arr[],
                                  int antal_medarbejder, int id) {
    for (int i = 0; i < antal_medarbejder; i++) {
        if (m_arr[i].id == id) {
            return i;
        }
    }

    return -1;
}

// Beregner den gennemsnitlige relative afvigelse i den aktuelle uge.
// Medarbejdere med 0 ønskede timer medregnes ikke.
static double gennemsnitlig_relativ_afvigelse(medarbejder_t m_arr[],
                                               int antal_medarbejder) {
    double sum = 0;
    int antal = 0;

    for (int i = 0; i < antal_medarbejder; i++) {
        if (m_arr[i].oenskedeTimer > 0) {
            sum += relativ_afvigelse(m_arr[i]);
            antal++;
        }
    }

    // Returnerer -1, hvis gennemsnittet ikke kan beregnes.
    if (antal == 0) {
        return -1;
    }

    return sum / antal;
}

// Forbedrer Greedys vagtplan ved at flytte én tildelt vagt ad gangen
// mellem medarbejdere. Best Neighbor vælger den overførsel,
// der giver den største reduktion i den samlede omkostning.
// Stopper, når ingen enkelt vagtoverførsel giver en forbedring.
void local_search_algoritme(void) {
    medarbejder_t m_arr[MAX_MEDARBEJDER];
    vagt_t v_arr[MAX_VAGTER];

    // Indlæser vagterne i et array
    int antal_vagter = indlaes_vagter(v_arr, MAX_VAGTER);

    if (antal_vagter <= 0) {
        return;
    }

    // Indlæser medarbejderne med de tildelte timer, som Greedy har gemt.
    int antal_medarbejder = indlaes_medarbejdere(m_arr);

    if (antal_medarbejder <= 0) {
        return;
    }
    // Historikken bruges både til fairness og til kontrol af
    // begrænsninger på tværs af uger.
    vagt_t tidligere_vagter[MAX_VAGTER];
    int historik_fundet;

    int antal_tidligere = indlaes_tidligere_vagter(
        v_arr, antal_vagter, tidligere_vagter,
        MAX_VAGTER, &historik_fundet);

    if (antal_tidligere < 0) {
        return;
    }

    // Anvender kun afvigelsen fra den foregående uges vagtplan.
    if (beregn_historisk_afvigelse(m_arr, antal_medarbejder,
                                  tidligere_vagter, antal_tidligere,
                                  historik_fundet) == 0) {
        printf("Ugyldig vagtperiode i historikken.\n");
        return;
    }

    // Gemmer startomkostningen, så resultatet senere kan sammenlignes
    // med den oprindelige vagtplan fra Greedy.
    int changes_made = 0;
    int antal_forbedringer = 0;
    double global_afvigelse = historisk_omkostning(m_arr, antal_medarbejder);
    double start_omkostning = global_afvigelse;
    double start_relativ_afvigelse =
        gennemsnitlig_relativ_afvigelse(m_arr, antal_medarbejder);

    printf("\n===== Local Search =====\n");
    printf("Starter optimering af vagtplanen.\n");
    printf("Startomkostning efter Greedy: %.2f\n", start_omkostning);

    // Fortsætter, indtil der ikke findes flere forbedringer.
    do {
        changes_made = 0;
        double best_so_far = global_afvigelse;

        // Indeks på den bedste overførsel i denne iteration.
        // Værdien -1 betyder, at der endnu ikke er fundet en forbedring.
        int bedste_vagt = -1;
        int bedste_medarbejder = -1;
        int tidligere_medarbejder = -1;
        int bedste_varighed = 0;

        for (int i = 0; i < antal_vagter; i++) {
            // Springer ledige vagter over.
            if (v_arr[i].medarbejder_id == 0) {
                continue;
            }

            // ID og indeks er ikke det samme.
            int gammel_medarbejder = find_medarbejder_index(
                m_arr, antal_medarbejder, v_arr[i].medarbejder_id);

            if (gammel_medarbejder == -1) {
                printf("Medarbejderen blev ikke fundet.\n");
                return;
            }

            time_t start = mktime(&v_arr[i].start);
            time_t slut = mktime(&v_arr[i].slut);
            int varighed = difftime(slut, start) / 3600;

            for (int j = 0; j < antal_medarbejder; j++) {
                // Springer den nuværende medarbejder over.
                if (j == gammel_medarbejder) {
                    continue;
                }

                // Undersøger kun kandidater, som ønsker timer og må overtage vagten
                // ifølge alle begrænsninger i den nuværende vagtplan.
                if (m_arr[j].oenskedeTimer > 0 &&
                    kan_tildeles(m_arr[j], v_arr[i], v_arr, antal_vagter,
                                 tidligere_vagter, antal_tidligere,
                                 historik_fundet) == 1) {

                    // Flytter timerne midlertidigt.
                    m_arr[gammel_medarbejder].tildelteTimer -= varighed;
                    m_arr[j].tildelteTimer += varighed;

                    // Selve vagtens ID-tildeling ændres ikke under afprøvningen.
                    // Omkostningen afhænger af timerne og den historiske afvigelse.
                    double lokal_omkostning =
                        historisk_omkostning(m_arr, antal_medarbejder);

                    // Gemmer kun en kandidat, hvis omkostningen er lavere end den
                    // hidtil bedste. Tolerancen undgår forbedringer, der alene skyldes
                    // afrunding af kommatal.
                    if (lokal_omkostning < best_so_far - 0.00000001) {
                        best_so_far = lokal_omkostning;
                        bedste_vagt = i;
                        bedste_medarbejder = j;
                        tidligere_medarbejder = gammel_medarbejder;
                        bedste_varighed = varighed;
                    }

                    // Fortryder ændringen, før næste kandidat undersøges.
                    m_arr[gammel_medarbejder].tildelteTimer += varighed;
                    m_arr[j].tildelteTimer -= varighed;
                }
            }
        }

        // Udfører Best Neighbor, efter at alle kandidater er undersøgt.
        if (bedste_vagt != -1) {
            // Viser kun den forbedring, der faktisk udføres.
            printf("\nForbedring %d: Vagt %d (%s)\n",
                   antal_forbedringer + 1, v_arr[bedste_vagt].id,
                   v_arr[bedste_vagt].rolle);
            printf("Flyttes fra %s (ID %d) til %s (ID %d)\n",
                   m_arr[tidligere_medarbejder].navn,
                   m_arr[tidligere_medarbejder].id,
                   m_arr[bedste_medarbejder].navn,
                   m_arr[bedste_medarbejder].id);
            printf("Tildelte timer: %s %d -> %d, %s %d -> %d\n",
                   m_arr[tidligere_medarbejder].navn,
                   m_arr[tidligere_medarbejder].tildelteTimer,
                   m_arr[tidligere_medarbejder].tildelteTimer - bedste_varighed,
                   m_arr[bedste_medarbejder].navn,
                   m_arr[bedste_medarbejder].tildelteTimer,
                   m_arr[bedste_medarbejder].tildelteTimer + bedste_varighed);
            printf("Omkostning: %.2f -> %.2f\n",
                   global_afvigelse, best_so_far);

            // Gennemfører den valgte overførsel permanent i begge arrays.
            m_arr[tidligere_medarbejder].tildelteTimer -= bedste_varighed;
            m_arr[bedste_medarbejder].tildelteTimer += bedste_varighed;

            v_arr[bedste_vagt].medarbejder_id =
                m_arr[bedste_medarbejder].id;

            // Den forbedrede vagtplan bliver udgangspunkt for næste iteration.
            global_afvigelse = best_so_far;
            changes_made = 1;
            antal_forbedringer++;
        }
    } while (changes_made != 0);

    // Gemmer afvigelsen fra den foregående uge sammen med de nye timer.

    // De opdaterede vagter indsættes i vores txt fil.
    FILE *fil = fopen("../src/vagtplaner/vagter.txt", "w");

    if (fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return;
    }

    for (int i = 0; i < antal_vagter; i++) {
        fprintf(fil, "%d %02d-%02d-%04d %02d:%02d "
                "%02d-%02d-%04d %02d:%02d %s %d %d\n",
                v_arr[i].id,
                v_arr[i].start.tm_mday,
                v_arr[i].start.tm_mon + 1,
                v_arr[i].start.tm_year + 1900,
                v_arr[i].start.tm_hour,
                v_arr[i].start.tm_min,
                v_arr[i].slut.tm_mday,
                v_arr[i].slut.tm_mon + 1,
                v_arr[i].slut.tm_year + 1900,
                v_arr[i].slut.tm_hour,
                v_arr[i].slut.tm_min,
                v_arr[i].rolle,
                v_arr[i].medarbejder_id,
                v_arr[i].minimumsalder);
    }

    // Kontrollerer om der er sket fejl ved lagring.
    int fejl = ferror(fil);

    if (fclose(fil) != 0 || fejl != 0) {
        printf("Fejl ved lagring af vagter.\n");
        return;
    }

    // De opdaterede medarbejdere indsættes i vores txt fil.
    FILE *m_fil = fopen("../src/medarbejder.txt", "w");

    if (m_fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return;
    }

    for (int i = 0; i < antal_medarbejder; i++) {
        fprintf(m_fil, "%d %s %d %s %d %d %.2lf\n",
                m_arr[i].id,
                m_arr[i].navn,
                m_arr[i].alder,
                m_arr[i].rolle,
                m_arr[i].oenskedeTimer,
                m_arr[i].tildelteTimer,
                m_arr[i].afvigelse);
    }

    // Kontrollerer om der er sket fejl ved lagring.
    fejl = ferror(m_fil);

    if (fclose(m_fil) != 0 || fejl != 0) {
        printf("Fejl ved lagring af medarbejdere.\n");
        return;
    }
    printf("\n===== Resultat af Local Search =====\n");
    if (antal_forbedringer == 0) {
        printf("Ingen forbedrende vagtoverførsler fundet.\n");
    } else {
        printf("Ingen yderligere forbedrende vagtoverførsler fundet.\n");
    }
    printf("Omkostning efter Greedy: %.2f\n", start_omkostning);
    printf("Omkostning efter Local Search: %.2f\n", global_afvigelse);
    printf("Antal forbedrende vagtoverførsler: %d\n", antal_forbedringer);
    if (start_omkostning > 0) {
        printf("Omkostningsreduktion i forhold til Greedy: %.2f %%\n",
               (start_omkostning - global_afvigelse) / start_omkostning * 100);
    } else {
        printf("Startomkostningen efter Greedy er allerede 0.\n");
    }

    if (historik_fundet) {
        printf("Omkostningen tager højde for afvigelser i den aktuelle og foregående uge.\n");
    } else {
        printf("Omkostningen tager kun højde for afvigelser i den aktuelle uge, da historik mangler.\n");
    }

    // Viser også den relative afvigelse for den aktuelle uge uden historik.
    double slut_relativ_afvigelse =
        gennemsnitlig_relativ_afvigelse(m_arr, antal_medarbejder);

    printf("\nGennemsnitlig relativ afvigelse (aktuel uge):\n");
    if (start_relativ_afvigelse >= 0 && slut_relativ_afvigelse >= 0) {
        printf("Efter Greedy: %.2f %%\n", start_relativ_afvigelse);
        printf("Efter Local Search: %.2f %%\n", slut_relativ_afvigelse);
    } else {
        printf("Kan ikke beregnes, da ingen medarbejdere ønsker timer.\n");
    }

}
