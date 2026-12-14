#include <stdio.h>
#include "greedy.h"
#include "schedule.h"
#include "employee.h"
#include "file_handler.h"
#include "constraints.h"
#include "fairness.h"

void greedy_algoritme(void) {
    int index = 0;

    medarbejder_t m_arr[MAX_MEDARBEJDER];
    medarbejder_t kandidater[MAX_MEDARBEJDER];
    medarbejder_t udvalgt;
    vagt_t v_arr[MAX_VAGTER];

    // Her indlæser vi vores medarbejdere ind i vores array
    int antal_medarbejder = indlaes_medarbejdere(m_arr);

    // Her indlæser vi vores vagter ind i et array
    int antal_vagter = indlaes_vagter(v_arr, MAX_VAGTER);

    // Kontrollerer indlæsningen
    if (antal_medarbejder <= 0 || antal_vagter <= 0) {
        printf("Ingen medarbejdere eller vagter indlæst.\n");
        return;
    }

    // Tjek for hver medarbejder, om de kan tildeles vagten.
    // Hvis ja, tilføjes de til et array over kandidater.
    for (int i = 0; i < antal_vagter; i++) {
        index = 0;

        for (int j = 0; j < antal_medarbejder; j++) {

            if (kan_tildeles(m_arr[j], v_arr[i],
                            v_arr, antal_vagter) == 1) {

                kandidater[index] = m_arr[j];
                index++;
            }
        }

        // Hvis ingen medarbejdere kan tage vagten
        if (index == 0) {
            continue;
        }

        // Her findes kandidaten med den største afvigelse
        minimax(kandidater, index, &udvalgt);

        // Medarbejderens ID tildeles til vagten
        v_arr[i].medarbejder_id = udvalgt.id;

        // Beregner vagtens varighed
        time_t start = mktime(&v_arr[i].start);
        time_t slut = mktime(&v_arr[i].slut);

        // Finder medarbejderen og opdaterer tildelte timer
        for (int k = 0; k < antal_medarbejder; k++) {

            if (m_arr[k].id == udvalgt.id) {

                m_arr[k].tildelteTimer +=
                    difftime(slut, start) / 3600;

                break;
            }
        }
    }

    // De opdaterede vagter indsættes i vores txt-fil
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

    fclose(fil);

    // De opdaterede medarbejdere indsættes i vores txt-fil
    FILE *m_fil = fopen("../src/medarbejder.txt", "w");

    if (m_fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return;
    }

    for (int i = 0; i < antal_medarbejder; i++) {

        fprintf(m_fil, "%d %s %d %s %d %d %.17g\n",
                m_arr[i].id,
                m_arr[i].navn,
                m_arr[i].alder,
                m_arr[i].rolle,
                m_arr[i].oenskedeTimer,
                m_arr[i].tildelteTimer,
                m_arr[i].afvigelse);
    }

    fclose(m_fil);

    return;
}