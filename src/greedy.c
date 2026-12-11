#include <stdio.h>
#include "greedy.h"
#include "schedule.h"
#include "employee.h"
#include "file_handler.h"
#include "constraints.h"

void greedy_algoritme(void) {
    int resultat;
    int medarbejder_id = 0;
    medarbejder_t m_arr[MAX_MEDARBEJDER];
    vagt_t v_arr[MAX_VAGTER];

    // Her indlæser vi vores medarbejdere ind i vores array af structs
    int antal_medarbejder = indlaes_medarbejdere(m_arr);
    // Her indlæser vi vores vagter ind i et array af structs
    int antal_vagter = indlaes_vagter(v_arr, MAX_VAGTER);

    if (antal_medarbejder < 0 || antal_vagter < 0) {
        return;
    }

    // Tjek for hver medarbejder, om de kan tildeles vagten
    for (int i = 0; i < antal_vagter; i++){
        medarbejder_id = 0;
        while (medarbejder_id < antal_medarbejder &&
               kan_tildeles(m_arr[medarbejder_id], v_arr[i],
                            v_arr, antal_vagter) != 1) {
            medarbejder_id++;
        }

        if (medarbejder_id == antal_medarbejder) {
            v_arr[i].medarbejder_id = 0;
            printf("Vagt id: %d kunne ikke tildeles.\n", v_arr[i].id);
            continue;
        }

        v_arr[i].medarbejder_id = m_arr[medarbejder_id].id;
        printf("Vagt id: %d har fået medarbejder id: %d\n",v_arr[i].id, m_arr[medarbejder_id].id);
        // TODO: SØRG FOR AT VAGTPLANEN FAKTISK OPTIMERER GLOBALT (så den er greedy)
    }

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
    return;

}