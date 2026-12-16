#include <stdio.h>
#include "greedy.h"
#include "schedule.h"
#include "employee.h"
#include "file_handler.h"
#include "constraints.h"
#include "fairness.h"

// Opretter en indledende vagtplan ved at vælge den bedst prioriterede
// medarbejder til hver vagt, uden at ændre tidligere valg undervejs.
// Returnerer 1 ved succes og 0 ved fejl.
int greedy_algoritme(void) {
    // index angiver antallet af egnede kandidater til den aktuelle vagt.
    int index = 0;
    medarbejder_t m_arr[MAX_MEDARBEJDER];
    medarbejder_t kandidater[MAX_MEDARBEJDER];
    medarbejder_t udvalgt;
    vagt_t v_arr[MAX_VAGTER];

    // Indlæser den aktuelle uges vagter i et array.
    int antal_vagter = indlaes_vagter(v_arr, MAX_VAGTER);

    if (antal_vagter <= 0) {
        return 0;
    }

    // Sidste uges vagter bruges til kontrol af hviletid og fridøgn
    // samt beregning af medarbejdernes historiske afvigelse.
    vagt_t tidligere_vagter[MAX_VAGTER];
    int historik_fundet;

    int antal_tidligere = indlaes_tidligere_vagter(
        v_arr, antal_vagter, tidligere_vagter,
        MAX_VAGTER, &historik_fundet);

    if (antal_tidligere < 0) {
        return 0;
    }

    // Nulstiller tildelte timer inden indlæsning, så timer fra en
    // tidligere plan ikke tælles med i den nye vagtplan.
    if (nulstil_tildelte_timer() == 0) {
        return 0;
    }

    int antal_medarbejder = indlaes_medarbejdere(m_arr);

    if (antal_medarbejder <= 0) {
        return 0;
    }

    // Beregner den fortegnede afvigelse fra den foregående uge.
    // Hvis sidste uges vagtplan ikke findes, sættes afvigelsen til 0.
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

    // Gennemgår én vagt ad gangen i den rækkefølge, de er indlæst.
    // For hver vagt opbygges et nyt array af egnede kandidater.
    for (int i = 0; i < antal_vagter; i++) {
        index = 0;

        // Medarbejderen skal ønske arbejdstimer og overholde alle
        // constraints, herunder rolle, alder, overlap, hviletid og fridøgn.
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

        // Vælger kandidaten med den højeste prioriteringsværdi.
        // Prioriteten afhænger af manglende timer og historisk afvigelse.
        // Ved samme prioritet vælges medarbejderen med det laveste ID.
        minimax_greedy(kandidater, index, &udvalgt);

        // Gemmer den valgte medarbejders ID i vagten, så tildelingen
        // indgår i constraint-kontrollen af de efterfølgende vagter.
        v_arr[i].medarbejder_id = udvalgt.id;

        // Omregner start og slut til tidspunkter, så vagtens
        // varighed kan beregnes i sekunder med difftime().
        time_t start = mktime(&v_arr[i].start);
        time_t slut = mktime(&v_arr[i].slut);

        // Finder medarbejderen i det oprindelige array ud fra ID.
        // Timerne opdateres med det samme, så prioriteten ved næste
        // vagttildeling afspejler den seneste tildeling.
        for (int k = 0; k < antal_medarbejder; k++) {
            if (m_arr[k].id == udvalgt.id) {
                m_arr[k].tildelteTimer += difftime(slut, start) / 3600;
                break;
            }
        }
    }

    // Gemmer den nye vagtplan i tekstfilen, når alle vagter er behandlet.
    FILE *fil = fopen("../src/vagtplaner/vagter.txt", "w");

    if (fil == NULL) {
        printf("Filen kunne ikke åbnes.\n");
        return 0;
    }

    // Konverterer måned og år fra struct tm til almindeligt datoformat.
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

    // Gemmer medarbejdernes opdaterede timer og historiske afvigelse,
    // så Local Search kan arbejde videre med den indledende vagtplan.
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