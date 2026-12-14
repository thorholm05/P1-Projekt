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

// Kontrollerer fridoegn paa tvaers af uger.
// Et fridoegn er 24 timer med 11 timers hvile umiddelbart inden.
// Der maa hoejst gaa 7 doegn mellem begyndelserne af to fridoegn.
int ugentligt_fridoegn(medarbejder_t m, vagt_t v,
                       vagt_t vagter[], int antal_vagter,
                       vagt_t tidligere[], int antal_tidligere,
                       int historik_fundet) {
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

    mandag.tm_mday += 7;
    mandag.tm_isdst = -1;
    time_t uge_slut = mktime(&mandag);

    // Begynder i sidste uge, hvis historikken er tilgaengelig.
    struct tm begyndelse = v.start;
    if (mktime(&begyndelse) == (time_t)-1) {
        return 0;
    }
    begyndelse.tm_mday -= (begyndelse.tm_wday + 6) % 7;
    if (historik_fundet == 1) {
        begyndelse.tm_mday -= 7;
    }
    begyndelse.tm_hour = 0;
    begyndelse.tm_min = 0;
    begyndelse.tm_sec = 0;
    begyndelse.tm_isdst = -1;
    time_t fri_start = mktime(&begyndelse);

    if (uge_start == (time_t)-1 || uge_slut == (time_t)-1 ||
        fri_start == (time_t)-1) {
        return 0;
    }

    time_t foerste_start = fri_start;
    time_t sidste_fridoegn = fri_start;
    int fundet = 0;

    // Finder de frie perioder i kronologisk raekkefoelge.
    while (fri_start < uge_slut) {
        time_t naeste_start = uge_slut;
        time_t naeste_slut = uge_slut;

        // i = -1 er den vagt, vi overvejer at tildele.
        for (int i = -1; i < antal_vagter + antal_tidligere; i++) {
            vagt_t aktuel = v;

            if (i >= 0 && i < antal_vagter) {
                aktuel = vagter[i];
                if (aktuel.medarbejder_id != m.id || aktuel.id == v.id) {
                    continue;
                }
            } else if (i >= antal_vagter) {
                aktuel = tidligere[i - antal_vagter];
                // Vagt-ID kan genbruges i forskellige uger.
                if (aktuel.medarbejder_id != m.id) {
                    continue;
                }
            }

            time_t start = mktime(&aktuel.start);
            time_t slut = mktime(&aktuel.slut);
            if (start == (time_t)-1 || slut == (time_t)-1 ||
                slut <= start) {
                return 0;
            }

            if (slut <= fri_start || start >= uge_slut) {
                continue;
            }

            if (start < naeste_start) {
                naeste_start = start;
                naeste_slut = slut;
            }
        }

        // I et interval paa mindst 35 timer kan et fridoegn placeres
        // efter de foerste 11 timers hvile.
        if (difftime(naeste_start, fri_start) >= 35 * 3600) {
            time_t tidligste_fridoegn = fri_start + 11 * 3600;

            if (fundet == 0) {
                // Ved historik maa fridoegnet gerne krydse ugegraensen.
                // Uden historik skal et helt fridoegn kunne ses i den aktuelle uge.
                int frist = 6 * 24 * 3600;
                if (historik_fundet == 1) {
                    frist = 7 * 24 * 3600;
                }
                if (difftime(tidligste_fridoegn, foerste_start) > frist) {
                    return 0;
                }
            } else if (difftime(tidligste_fridoegn, sidste_fridoegn) > 7 * 24 * 3600) {
                return 0;
            }

            // Vaelger den senest mulige placering i den frie periode.
            // Laengere frihed kan rumme flere fridoegn.
            sidste_fridoegn = naeste_start - 24 * 3600;
            fundet = 1;
        } else if (fundet == 1 && naeste_start == uge_slut &&
                   difftime(uge_slut, fri_start) >= 11 * 3600 &&
                   difftime(fri_start + 11 * 3600, sidste_fridoegn) <= 7 * 24 * 3600) {
            // Et fridoegn kan begynde sidst i ugen og slutte i naeste uge.
            // Den resterende frihed skal kontrolleres, naar naeste uge planlaegges.
            return 1;
        }

        fri_start = naeste_slut;
    }

    if (fundet == 0) {
        return 0;
    }

    // Naeste fridoegn maa ikke allerede vaere forfaldent.
    if (difftime(uge_slut, sidste_fridoegn) > 7 * 24 * 3600) {
        return 0;
    }

    return 1;
}

// Tjekker om en medarbejder må få tildelt en vagt, ved at samle alle constraints
int kan_tildeles(medarbejder_t m, vagt_t v,
                 vagt_t vagter[], int antal_vagter,
                 vagt_t tidligere[], int antal_tidligere,
                 int historik_fundet) {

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

    // Kontrollerer ogsaa overlap og hviletid mod sidste uges vagter.
    for (int i = 0; i < antal_tidligere; i++) {
        if (tidligere[i].medarbejder_id == m.id) {
            if (overlapper(tidligere[i], v) == 1 ||
                hviletid(tidligere[i], v) == 0) {
                return 0;
            }
        }
    }

    // Tjekker om medarbejderen stadig har et ugentligt fridøgn.
    if (ugentligt_fridoegn(m, v, vagter, antal_vagter,
                          tidligere, antal_tidligere, historik_fundet) == 0) {
        return 0;
    }

    return 1;
}