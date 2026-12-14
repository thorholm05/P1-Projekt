#include <stdlib.h>
#include "fairness.h"
#include "types.h"

// Beregner medarbejderens afvigelse
double relativ_afvigelse(medarbejder_t m) {
    if (m.oenskedeTimer <= 0) {
        return -1;
    }

    int afvigelse = (m.oenskedeTimer - m.tildelteTimer);

    return (double)afvigelse * afvigelse
           / m.oenskedeTimer * 100;
}

// Finder den største afvigelse blandt alle medarbejdere med minimax (nævnt i teori)
double minimax(medarbejder_t medarbejdere[], int antal_medarbejdere, medarbejder_t* stoerst) {

    double max_afvigelse = 0;

    for (int i = 0; i < antal_medarbejdere; i++) {

        // Beregner den nuværende medarbejders afvigelse
        double afvigelse = relativ_afvigelse(medarbejdere[i]);

        // Returnerer -1, hvis afvigelsen ikke kan beregnes
        if (afvigelse < 0) {
            return -1;
        }

        // Tjekker om afvigelsen er større end den nuværende største
        if (afvigelse > max_afvigelse) {

            // Opdaterer den største afvigelse
            max_afvigelse = afvigelse;
            *stoerst = medarbejdere[i];
        }
    }

    return max_afvigelse;
}

// Eksempel:
// Tre medarbejdere har en afvigelse på 40, 5 og 30.
// Funktionen gennemgår medarbejderne én ad gangen og gemmer
// den største afvigelse, som i dette tilfælde er 40.
// Local Search skal prøve at ændre vagtplanen så den største afvigelse bliver så lille som muligt.

double prioriterings_funktion(medarbejder_t m) {
    if (m.oenskedeTimer < 1) {
        return -1;
    }
    int afvigelse = m.oenskedeTimer - m.tildelteTimer;
    return ((double)afvigelse / m.oenskedeTimer * 100) - m.afvigelse;
}

void minimax_greedy(medarbejder_t medarbejdere[], int antal_medarbejdere, medarbejder_t* hoejest) {
    if (antal_medarbejdere <= 0) {
        return;
    }

    // Starter med den første kandidat, også hvis prioriteten er negativ.
    *hoejest = medarbejdere[0];
    double max_prioritering = prioriterings_funktion(medarbejdere[0]);

    for (int i = 1; i < antal_medarbejdere; i++) {
        double prioritering = prioriterings_funktion(medarbejdere[i]);

        // Ved samme prioritet vælges medarbejderen med det laveste ID.
        if (prioritering > max_prioritering ||
            (prioritering == max_prioritering &&
             medarbejdere[i].id < hoejest->id)) {
            max_prioritering = prioritering;
            *hoejest = medarbejdere[i];
        }
    }
}
