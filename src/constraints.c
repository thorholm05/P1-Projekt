#include <string.h>
#include <time.h>

#include "constraints.h"
#include "types.h"

// Funktion der tjekker om medarbejderens rolle passer til vagten
int korrekt_rolle(medarbejder_t m, vagt_t v) {
    if (strcmp(m.rolle, v.rolle) == 0) {
        return 1;
    }

    return 0;
}

// Tjekker om medarbejderen opfylder vagtens alderskrav
int korrekt_alder(medarbejder_t m, vagt_t v) {
    if (m.alder >= v.minimumsalder) {
        return 1;
    }

    return 0;
}

// Tjekker om to vagter overlapper
int overlapper(vagt_t v1, vagt_t v2) {
    time_t start1 = mktime(&v1.start);
    time_t slut1 = mktime(&v1.slut);

    time_t start2 = mktime(&v2.start);
    time_t slut2 = mktime(&v2.slut);

    if (start1 < slut2 && start2 < slut1) {
        return 1;
    }

    return 0;
}

// Tjekker om der er mindst 11 timers hviletid mellem to vagter
int hviletid(vagt_t v1, vagt_t v2) {
    time_t start1 = mktime(&v1.start);
    time_t slut1 = mktime(&v1.slut);

    time_t start2 = mktime(&v2.start);
    time_t slut2 = mktime(&v2.slut);

    // Difftime beregner forskellen mellem to tidspunkter i sekunder.
    // difftime(start2, slut1) beregner tiden fra vagt 1 slutter, til vagt 2 starter
    // difftime(start1, slut2) gør det omvendte, hvis vagt 2 kommer først
    // Vi trækker den ene vagts sluttidspunkt fra den anden vagts starttidspunkt.
    // 11 * 3600 omregner 11 timer til sekunder.
    // Vi bruger ||, da vi ikke ved, hvilken vagt der kommer først.

    if (difftime(start2, slut1) >= 11 * 3600 ||
        difftime(start1, slut2) >= 11 * 3600) {

        return 1;
        }

    return 0;
}

// Kontrollerer om medarbejderen har mindst 35 timers sammenhængende fri
// i den kalenderuge, hvor den nye vagt starter.
int ugentligt_fridoegn(medarbejder_t m, vagt_t v,
                       vagt_t vagter[], int antal_vagter) {
    // Finder mandag kl. 00:00 i vagtens uge
    struct tm mandag = v.start;
    if (mktime(&mandag) == (time_t)-1) {
        return 0;
    }
    mandag.tm_mday -= (mandag.tm_wday + 6) % 7;
    mandag.tm_hour = 0;
    mandag.tm_min = 0;
    mandag.tm_sec = 0;
    mandag.tm_isdst = -1;

    time_t uge_start = mktime(&mandag);

    // Finder starten af den efterfølgende uge
    mandag.tm_mday += 7;
    mandag.tm_isdst = -1;
    time_t uge_slut = mktime(&mandag);

    if (uge_start == (time_t)-1 || uge_slut == (time_t)-1) {
        return 0;
    }

    time_t fri_start = uge_start;

    // Finder den naeste vagt kronologisk, uanset rækkefølgen i arrayet.
    while (fri_start < uge_slut) {
        time_t naeste_start = uge_slut;
        time_t naeste_slut = uge_slut;

        // i = -1 er den vagt, vi overvejer at tildele.
        for (int i = -1; i < antal_vagter; i++) {
            vagt_t aktuel = v;

            if (i >= 0) {
                if (vagter[i].medarbejder_id != m.id ||
                    vagter[i].id == v.id) {
                    continue;
                }
                aktuel = vagter[i];
            }

            time_t start = mktime(&aktuel.start);
            time_t slut = mktime(&aktuel.slut);

            if (start == (time_t)-1 || slut == (time_t)-1 ||
                slut <= start) {
                return 0;
            }

            // Springer vagter over, som er afsluttet eller ligger efter ugen.
            if (slut <= fri_start || start >= uge_slut) {
                continue;
            }

            if (start < naeste_start) {
                naeste_start = start;
                naeste_slut = slut;
            }
        }

        // Tjekker den frie periode inden naeste vagt eller ugens afslutning.
        if (difftime(naeste_start, fri_start) >= 35 * 3600) {
            return 1;
        }

        fri_start = naeste_slut;
    }

    return 0;
}

// Tjekker om en medarbejder må få tildelt en vagt, ved at samle alle constraints
int kan_tildeles(medarbejder_t m, vagt_t v,
                 vagt_t vagter[], int antal_vagter) {

    // Tjekker om medarbejderens rolle passer
    if (korrekt_rolle(m, v) == 0) {
        return 0;
    }

    // Tjekker om medarbejderen opfylder vagtens alderskrav
    if (korrekt_alder(m, v) == 0) {
        return 0;
    }

    // Gennemgår alle eksisterende vagter
    for (int i = 0; i < antal_vagter; i++) {

        // Tjekker medarbejderens allerede tildelte vagter
        if (vagter[i].medarbejder_id == m.id &&
            vagter[i].id != v.id) {

            if (overlapper(vagter[i], v) == 1) {
                return 0;
            }

            if (hviletid(vagter[i], v) == 0) {
                return 0;
            }
            }
    }

    // Tjekker om medarbejderen stadig har et ugentligt fridøgn.
    if (ugentligt_fridoegn(m, v, vagter, antal_vagter) == 0) {
        return 0;
    }

    return 1;
}