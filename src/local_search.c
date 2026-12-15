#include <stdio.h>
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
    //TODO: Lav et loop, som kører indtil der ikke længere kan laves en 'bedre' ændring.
    // Find ud af hvilken medarbejder der er 'Best Neighbor', hvis den er bedre skal den udføre ændringen og køre næste iteration.
    // Vi kan bruge minimax til at finde best neighbor. Men vi skal lave en funktion, som udregner en værdi
    // som viser hvor fair vagtplanen er. Den værdi skal vi bruge til at bestemme om ændringen er bedre.

    do {

    }
    while ();
}