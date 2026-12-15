#include <stdio.h>
#include <float.h>
#include "local_search.h"
#include "schedule.h"
#include "employee.h"
#include "file_handler.h"
#include "constraints.h"
#include "fairness.h"

void local_search_algoritme(void) {
    int index = 0;
    medarbejder_t m_arr[MAX_MEDARBEJDER];
    vagt_t v_arr[MAX_VAGTER];
    medarbejder_t kandidater[MAX_MEDARBEJDER];

    // Indlæser vagterne i et array
    int antal_vagter = indlaes_vagter(v_arr, MAX_VAGTER);

    if (antal_vagter <= 0) {
        return;
    }

    // Indlæser medarbejderne i et array
    int antal_medarbejder = indlaes_medarbejdere(m_arr);

    if (antal_medarbejder <= 0) {
        return;
    }
    vagt_t tidligere_vagter[MAX_VAGTER];
    int historik_fundet;

    int antal_tidligere = indlaes_tidligere_vagter(
        v_arr, antal_vagter, tidligere_vagter,
        MAX_VAGTER, &historik_fundet);

    if (antal_tidligere < 0) {
        return;
    }
    //TODO: Lav et loop, som kører indtil der ikke længere kan laves en 'bedre' ændring.
    // Find ud af hvilken medarbejder der er 'Best Neighbor', hvis den er bedre skal den udføre ændringen og køre næste iteration.
    // Vi skal lave en funktion, som udregner en værdi som viser hvor fair vagtplanen er.
    // Den værdi skal vi bruge til at bestemme om ændringen er bedre.

    // Her starter hovedløkken for local search. For hver iteration skal
    int changes_made = 0;
    double global_afvigelse = samlet_omkostning(m_arr, antal_medarbejder);
    do {
        changes_made = 0;
        for (int i = 0; i < antal_vagter; i++) {
            //Constraints for alle medarbejdere pr. vagt
            index = 0;
            time_t start = mktime(&v_arr[i].start);
            time_t slut = mktime(&v_arr[i].slut);
            int varighed = difftime(slut, start) / 3600;
            double best_so_far = DBL_MAX;
            int best_medarbejder_so_far = 0;
            for (int j = 0; j < antal_medarbejder; j++){
                if (m_arr[j].oenskedeTimer > 0 &&
                    kan_tildeles(m_arr[j], v_arr[i], v_arr, antal_vagter,
                                 tidligere_vagter, antal_tidligere,
                                 historik_fundet) == 1) {
                    kandidater[index] = m_arr[j];
                    index++;


                    int ny_medarbejder = m_arr[j].id;
                    int gammel_medarbejder = v_arr[i].medarbejder_id;

                    // Her trækker vi vagtens varighed fra de tildelte timer for den gamle medarbejder
                    m_arr[gammel_medarbejder].tildelteTimer -= varighed;
                    //lav ændringen på vagt
                    v_arr[i].medarbejder_id = ny_medarbejder;
                    // Her lægger vi vagtens varighed oven i tildelte timer for den nye medarbejder
                    m_arr[ny_medarbejder].tildelteTimer += varighed;

                    double lokal_omkostning = samlet_omkostning(m_arr, antal_medarbejder);
                    if (lokal_omkostning < best_so_far) {
                        best_so_far = lokal_omkostning;
                        best_medarbejder_so_far = v_arr[i].medarbejder_id;
                    }

                    // Her trækker vi vagtens varighed fra de tildelte timer for den gamle medarbejder
                    m_arr[ny_medarbejder].tildelteTimer -= varighed;
                    //lav ændringen på vagt
                    v_arr[i].medarbejder_id = gammel_medarbejder;
                    // Her lægger vi vagtens varighed oven i tildelte timer for den nye medarbejder
                    m_arr[gammel_medarbejder].tildelteTimer += varighed;
                }

            }
            if (best_so_far < global_afvigelse) {
                int ny_medarbejder = m_arr[best_medarbejder_so_far].id;
                int gammel_medarbejder = v_arr[i].medarbejder_id;
                //lav ændring
                // Her trækker vi vagtens varighed fra de tildelte timer for den gamle medarbejder
                m_arr[gammel_medarbejder].tildelteTimer -= varighed;
                //lav ændringen på vagt
                v_arr[i].medarbejder_id = ny_medarbejder;
                // Her lægger vi vagtens varighed oven i tildelte timer for den nye medarbejder
                m_arr[ny_medarbejder].tildelteTimer += varighed;
                changes_made = 1;
                global_afvigelse = best_so_far;
                break;
            }
        }
    }
    while (changes_made != 0);

    for (int i = 0; i < antal_medarbejder;i++) {
        m_arr[i].afvigelse = relativ_afvigelse(m_arr[i]);
    }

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
}
