#include <stdlib.h>
#include "fairness.h"
#include "types.h"

// Beregner medarbejderens kvadrerede omkostning
double kvadreret_afvigelse(medarbejder_t m) {
    if (m.oenskedeTimer <= 0) {
        return 0;
    }

    int afvigelse = m.oenskedeTimer - m.tildelteTimer;

    return (double)afvigelse * afvigelse
           / m.oenskedeTimer * 100;
}

// Beregner medarbejderens relative afvigelse
double relativ_afvigelse(medarbejder_t m) {
    if (m.oenskedeTimer <= 0) {
        return 0;
    }

    int afvigelse = abs(m.oenskedeTimer - m.tildelteTimer);
    //abs() funktionen returnerer den absolutte (positive) værdi.

    return (double)afvigelse / m.oenskedeTimer * 100;
}

// Finder den største relative afvigelse blandt medarbejderne
double minimax(medarbejder_t medarbejdere[],
               int antal_medarbejdere,
               medarbejder_t *stoerst) {

    double max_afvigelse = 0;

    for (int i = 0; i < antal_medarbejdere; i++) {

        // Spring medarbejdere over, som ønsker 0 timer
        if (medarbejdere[i].oenskedeTimer <= 0) {
            continue;
        }

        double afvigelse = relativ_afvigelse(medarbejdere[i]);

        if (afvigelse > max_afvigelse) {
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
// Minimax bruges til at evaluere den største individuelle afvigelse.

// Beregner Greedys prioritet som den aktuelle procentvise mangel
// på timer minus sidste uges fortegnede afvigelse.
// En negativ historisk afvigelse øger dermed prioriteten.
double prioriterings_funktion(medarbejder_t m) {
    if (m.oenskedeTimer < 1) {
        return -1;
    }
    int afvigelse = m.oenskedeTimer - m.tildelteTimer;
    return ((double)afvigelse / m.oenskedeTimer * 100) - m.afvigelse;
}

// Gennemgår kandidaterne og gemmer medarbejderen med den højeste
// prioriteringsværdi gennem pointeren hoejest.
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

// Beregner vagtplanens samlede omkostning
double samlet_omkostning(medarbejder_t medarbejdere[],
                         int antal_medarbejdere) {

    double omkostning = 0;

    for (int i = 0; i < antal_medarbejdere; i++) {
        omkostning += kvadreret_afvigelse(medarbejdere[i]);
    }

    return omkostning;
}

// Beregner omkostningen med afvigelsen fra sidste uge.
double historisk_omkostning(medarbejder_t medarbejdere[],
                            int antal_medarbejdere) {
    double omkostning = 0;

    for (int i = 0; i < antal_medarbejdere; i++) {
        medarbejder_t m = medarbejdere[i];

        if (m.oenskedeTimer <= 0) {
            continue;
        }

        // Omregner sidste uges procentvise afvigelse til timer.
        double historisk_afvigelse =
            m.afvigelse / 100.0 * m.oenskedeTimer;

        // Samlet afvigelse for den aktuelle og foregående uge.
        double afvigelse =
            m.tildelteTimer - m.oenskedeTimer + historisk_afvigelse;

        omkostning += afvigelse * afvigelse
                      / m.oenskedeTimer * 100;
    }

    return omkostning;
}

// Beregner afvigelsen fra den foregående uges arkiverede vagter.
// Uden historik anvendes 0. De ønskede timer antages at være uændrede.
int beregn_historisk_afvigelse(medarbejder_t medarbejdere[],
                              int antal_medarbejdere,
                              vagt_t tidligere[], int antal_tidligere,
                              int historik_fundet) {
    for (int i = 0; i < antal_medarbejdere; i++) {
        medarbejdere[i].afvigelse = 0;

        if (historik_fundet == 0 || medarbejdere[i].oenskedeTimer <= 0) {
            continue;
        }

        int tidligere_timer = 0;

        for (int j = 0; j < antal_tidligere; j++) {
            if (tidligere[j].medarbejder_id != medarbejdere[i].id) {
                continue;
            }

            // Bruger kopier, da mktime kan ændre struct tm.
            struct tm start_dato = tidligere[j].start;
            struct tm slut_dato = tidligere[j].slut;
            time_t start = mktime(&start_dato);
            time_t slut = mktime(&slut_dato);

            if (start == (time_t)-1 || slut == (time_t)-1 || slut <= start) {
                return 0;
            }

            tidligere_timer += (int)(difftime(slut, start) / 3600);
        }

        // Negativ afvigelse ved for få timer og positiv ved for mange.
        medarbejdere[i].afvigelse =
            ((double)tidligere_timer - medarbejdere[i].oenskedeTimer)
            / medarbejdere[i].oenskedeTimer * 100;
    }

    return 1;
}
