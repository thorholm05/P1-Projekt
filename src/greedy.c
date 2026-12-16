#include <stdio.h>
#include "greedy.h"
#include "schedule.h"
#include "employee.h"
#include "file_handler.h"
#include "constraints.h"
#include "fairness.h"

int greedy_algoritme(void) {
    int index = 0;
    medarbejder_t m_arr[MAX_MEDARBEJDER];
    medarbejder_t kandidater[MAX_MEDARBEJDER];
    medarbejder_t udvalgt;
    vagt_t v_arr[MAX_VAGTER];

    // Indlæser vagterne og kontrollerer historikken.
    int antal_vagter = indlaes_vagter(v_arr, MAX_VAGTER);

    if (antal_vagter <= 0) {
        return 0;
    }

    vagt_t tidligere_vagter[MAX_VAGTER];
    int historik_fundet;

    int antal_tidligere = indlaes_tidligere_vagter(
        v_arr, antal_vagter, tidligere_vagter,
        MAX_VAGTER, &historik_fundet);

    if (antal_tidligere < 0) {
        return 0;
    }

    // Nulstiller timerne i medarbejder.txt før indlæsning.
    if (nulstil_tildelte_timer() == 0) {
        return 0;
    }

    int antal_medarbejder = indlaes_medarbejdere(m_arr);

    if (antal_medarbejder <= 0) {
        return 0;
    }

    // Anvender kun afvigelsen fra den foregående uges vagtplan.
    if (beregn_historisk_afvigelse(m_arr, antal_medarbejder,
                                  tidligere_vagter, antal_tidligere,
                                  historik_fundet) == 0) {
        printf("Ugyldig vagtperiode i historikken.\n");
        return 0;
    }

    // Starter en ny vagtplan uden eksisterende tildelinger.
    for (int i = 0; i < antal_vagter; i++) {
        v_arr[i].medarbejder_id = 0;
    }

    // Tjek for hver medarbejder, om de kan tildeles vagten.
    // Hvis ja, tilføjes de til et array over kandidater.
    for (int i = 0; i < antal_vagter; i++) {
        index = 0;

        for (int j = 0; j < antal_medarbejder; j++) {
            if (m_arr[j].oenskedeTimer > 0 &&
                kan_tildeles(m_arr[j], v_arr[i], v_arr, antal_vagter,
                             tidligere_vagter, antal_tidligere,
                             historik_fundet) == 1) {

                kandidater[index] = m_arr[j];
                index++;
            }
        }

        // Hvis ingen kandidater opfylder kravene,
        // forbliver vagten ledig.
        if (index == 0) {
            continue;
        }

        // Finder kandidaten med den højeste prioritet.
        minimax_greedy(kandidater, index, &udvalgt);

        // Medarbejderens id tildeles til vagten.
        v_arr[i].medarbejder_id = udvalgt.id;

        // Vi undersøger hvilken medarbejder i m_arr,
        // der svarer til vores udvalgte medarbejder,
        // og ændrer medarbejderens tildelteTimer.
        time_t start = mktime(&v_arr[i].start);
        time_t slut = mktime(&v_arr[i].slut);

        for (int k = 0; k < antal_medarbejder; k++) {
            if (m_arr[k].id == udvalgt.id) {
                m_arr[k].tildelteTimer += difftime(slut, start) / 3600;
                break;
            }
        }
    }

    // De opdaterede vagter indsættes i vores txt fil.
    FILE *fil = fopen("../src/vagtplaner/vagter.txt", "w");

    if (fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return 0;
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
        return 0;
    }
    // Gemmer afvigelsen fra den foregående uge.

    // De opdaterede medarbejdere indsættes i vores txt fil.
    FILE *m_fil = fopen("../src/medarbejder.txt", "w");

    if (m_fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return 0;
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
        return 0;
    }

    return 1;
}