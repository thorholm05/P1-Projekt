#include <stdio.h>
#include <string.h>
#include <time.h>

#include "constraints.h"
#include "fairness.h"
#include "file_handler.h"
#include "greedy.h"
#include "local_search.h"
#include "schedule.h"

// Returnerer fejl til CTest, også når programmet bygges i Release.
#define CHECK(betingelse) do { \
    if (!(betingelse)) { \
        fprintf(stderr, "Fejl på linje %d: %s\n", __LINE__, #betingelse); \
        return 1; \
    } \
} while (0)

// Sammenligner kommatal med en lille tolerance på grund af afrunding.
static int naesten_ens(double a, double b) {
    double forskel = a - b;
    return forskel > -0.000001 && forskel < 0.000001;
}

// Testdatoer i januar 2027, uden skift mellem sommer- og vintertid.
static struct tm dato(int dag, int time, int minut) {
    struct tm d = {0};
    d.tm_year = 2027 - 1900;
    d.tm_mon = 0;
    d.tm_mday = dag;
    d.tm_hour = time;
    d.tm_min = minut;
    d.tm_isdst = -1;
    return d;
}

// Opretter en medarbejder med de angivne timer til testene.
static medarbejder_t medarbejder(int id, int oenskede, int tildelte) {
    medarbejder_t m = {0};
    m.id = id;
    m.alder = 20;
    strcpy(m.rolle, "Kok");
    m.oenskedeTimer = oenskede;
    m.tildelteTimer = tildelte;
    return m;
}

// Opretter en fiktiv kokkevagt med start og slut på samme dato.
static vagt_t vagt(int id, int dag, int start, int slut) {
    vagt_t v = {0};
    v.id = id;
    v.start = dato(dag, start, 0);
    v.slut = dato(dag, slut, 0);
    strcpy(v.rolle, "Kok");
    return v;
}

// Tester både en korrekt og en forkert arbejdsrolle.
static int test_rolle(void) {
    medarbejder_t m = medarbejder(1, 20, 0);
    vagt_t v = vagt(1, 4, 8, 16);
    CHECK(korrekt_rolle(m, v) == 1);
    strcpy(v.rolle, "Tjener");
    CHECK(korrekt_rolle(m, v) == 0);
    return 0;
}

// Tester grænsen på 18 år og en vagt uden minimumsalder.
static int test_alder(void) {
    medarbejder_t m = medarbejder(1, 20, 0);
    vagt_t v = vagt(1, 4, 8, 16);
    v.minimumsalder = 18;
    m.alder = 17;
    CHECK(korrekt_alder(m, v) == 0);
    m.alder = 18;
    CHECK(korrekt_alder(m, v) == 1);
    v.minimumsalder = 0;
    m.alder = 17;
    CHECK(korrekt_alder(m, v) == 1);
    return 0;
}

// Tester overlappende, sammenhængende og adskilte vagter.
static int test_overlap(void) {
    vagt_t a = vagt(1, 4, 8, 16);
    CHECK(overlapper(a, vagt(2, 4, 15, 20)) == 1);
    CHECK(overlapper(a, vagt(2, 4, 16, 20)) == 0);
    CHECK(overlapper(a, vagt(2, 5, 8, 16)) == 0);
    return 0;
}

// Tester grænsen for 11 timers hvile i begge tidsrækkefølger.
static int test_hviletid(void) {
    vagt_t a = vagt(1, 4, 14, 23);
    vagt_t b = vagt(2, 5, 10, 18);
    CHECK(hviletid(a, b) == 1); // Præcis 11 timer.
    CHECK(hviletid(b, a) == 1);
    b.start.tm_hour = 9;
    b.start.tm_min = 59;
    CHECK(hviletid(a, b) == 0); // 10 timer og 59 minutter.
    return 0;
}

// Tester en uge med og uden sammenhængende fri.
static int test_fridoegn(void) {
    medarbejder_t m = medarbejder(1, 40, 0);
    vagt_t vagter[6];
    for (int i = 0; i < 6; i++) {
        vagter[i] = vagt(i + 1, 4 + i, 8, 16);
        vagter[i].medarbejder_id = m.id;
    }

    // Arbejde mandag til lørdag efterlader kun 32 timer i ugen.
    CHECK(ugentligt_fridoegn(m, vagter[5], vagter, 5,
                           NULL, 0, 0) == 0);
    // Arbejde mandag til fredag efterlader 56 timers frihed.
    CHECK(ugentligt_fridoegn(m, vagter[4], vagter, 4,
                           NULL, 0, 0) == 1);
    return 0;
}

// Tester samlet begrænsnings-kontrol ved en lovlig tildeling,
// et overlap og samtidige vagter for forskellige medarbejdere.
static int test_tildeling(void) {
    medarbejder_t m = medarbejder(1, 20, 0);
    vagt_t eksisterende = vagt(1, 4, 8, 16);
    eksisterende.medarbejder_id = m.id;
    vagt_t ny = vagt(2, 5, 8, 16);

    CHECK(kan_tildeles(m, ny, &eksisterende, 1, NULL, 0, 0) == 1);
    ny.start = dato(4, 15, 0);
    ny.slut = dato(4, 19, 0);
    CHECK(kan_tildeles(m, ny, &eksisterende, 1, NULL, 0, 0) == 0);

    // To forskellige medarbejdere må godt arbejde samtidig.
    eksisterende.medarbejder_id = 2;
    CHECK(kan_tildeles(m, ny, &eksisterende, 1, NULL, 0, 0) == 1);
    return 0;
}

// Tester hviletiden fra søndag til mandag med og uden historik,
// også når samme vagt-ID bruges i begge uger.
static int test_historisk_hviletid(void) {
    medarbejder_t m = medarbejder(1, 20, 0);
    vagt_t gammel = vagt(1, 10, 14, 23);
    gammel.medarbejder_id = m.id;
    vagt_t ny = vagt(1, 11, 8, 16);

    // Søndag til mandag: kun 9 timers hvile, selv med samme vagt-ID.
    CHECK(kan_tildeles(m, ny, NULL, 0, &gammel, 1, 1) == 0);
    CHECK(kan_tildeles(m, ny, NULL, 0, NULL, 0, 0) == 1);
    ny.start = dato(11, 10, 0);
    CHECK(kan_tildeles(m, ny, NULL, 0, &gammel, 1, 1) == 1);
    return 0;
}

// Sammenligner fairness-funktionernes resultater med kendte
// matematiske værdier, inklusive en medarbejder med 0 ønskede timer.
static int test_fairness(void) {
    medarbejder_t m[] = {
        medarbejder(1, 20, 15),
        medarbejder(2, 10, 15),
        medarbejder(3, 0, 0)
    };
    medarbejder_t stoerst = {0};

    CHECK(naesten_ens(relativ_afvigelse(m[0]), 25));
    CHECK(naesten_ens(kvadreret_afvigelse(m[0]), 125));
    CHECK(naesten_ens(kvadreret_afvigelse(m[1]), 250));
    CHECK(naesten_ens(kvadreret_afvigelse(m[2]), 0));
    CHECK(naesten_ens(relativ_afvigelse(m[2]), 0));
    CHECK(naesten_ens(samlet_omkostning(m, 3), 375));
    CHECK(naesten_ens(minimax(m, 3, &stoerst), 50));
    CHECK(stoerst.id == 2);
    return 0;
}

// Tester Greedys kandidatvalg ved ens, historiske og negative prioriteter.
static int test_prioritering(void) {
    medarbejder_t m[] = {medarbejder(2, 20, 10), medarbejder(1, 20, 10)};
    medarbejder_t valgt = {0};
    CHECK(naesten_ens(prioriterings_funktion(m[0]), 50));

    minimax_greedy(m, 2, &valgt);
    CHECK(valgt.id == 1); // Laveste ID ved samme prioritet.

    m[0].afvigelse = -25;
    minimax_greedy(m, 2, &valgt);
    CHECK(valgt.id == 2);

    m[0].afvigelse = 100;
    m[1].afvigelse = 110;
    minimax_greedy(m, 2, &valgt);
    CHECK(valgt.id == 2); // Virker også ved negative prioriteter.
    return 0;
}

// Tester beregning af historisk afvigelse og omkostning,
// både når tidligere vagter findes og når historikken mangler.
static int test_historisk_afvigelse(void) {
    medarbejder_t m[] = {medarbejder(1, 10, 12)};
    vagt_t gammel = vagt(1, 4, 8, 16);
    gammel.medarbejder_id = 1;

    CHECK(beregn_historisk_afvigelse(m, 1, &gammel, 1, 1) == 1);
    CHECK(naesten_ens(m[0].afvigelse, -20));
    CHECK(naesten_ens(historisk_omkostning(m, 1), 0));

    CHECK(beregn_historisk_afvigelse(m, 1, NULL, 0, 0) == 1);
    CHECK(naesten_ens(m[0].afvigelse, 0));
    CHECK(naesten_ens(historisk_omkostning(m, 1), 40));
    return 0;
}

// Bruger en midlertidig fil, ikke den reelle vagtplan.
static int laes_testlinje(const char *linje, vagt_t *v) {
    FILE *fil = tmpfile();
    if (fil == NULL) {
        return -2;
    }
    if (fputs(linje, fil) == EOF) {
        fclose(fil);
        return -2;
    }
    rewind(fil);
    int resultat = laes_vagt(fil, v);
    fclose(fil);
    return resultat;
}

// Tester indlæsning af nyt og gammelt filformat samt ugyldige data.
static int test_filformat(void) {
    vagt_t v = {0};
    CHECK(laes_testlinje("1 04-01-2027 08:00 04-01-2027 16:00 Kok 2 18\n", &v) == 1);
    CHECK(v.id == 1 && v.medarbejder_id == 2 && v.minimumsalder == 18);
    CHECK(v.start.tm_mon == 1 && v.start.tm_year == 2027);
    CHECK(laes_testlinje("1 04-01-2027 08:00 04-01-2027 16:00 Kok 0\n", &v) == 1);
    CHECK(v.minimumsalder == 0); // Ældre filformat.
    CHECK(laes_testlinje("1 04-01-2027 08:00 04-01-2027 16:00 Kok 0 15\n", &v) == 0);
    CHECK(laes_testlinje("ugyldig linje\n", &v) == 0);
    return 0;
}

// Tester at hele timers varighed accepteres, mens brudte,
// negative og nul timers varigheder afvises.
static int test_varighed(void) {
    vagt_t v = {0};
    CHECK(laes_testlinje("1 04-01-2027 08:30 04-01-2027 12:30 Kok 0 0\n", &v) == 1);
    CHECK(laes_testlinje("1 04-01-2027 08:00 04-01-2027 12:30 Kok 0 0\n", &v) == 0);
    CHECK(laes_testlinje("1 04-01-2027 12:00 04-01-2027 08:00 Kok 0 0\n", &v) == 0);
    CHECK(laes_testlinje("1 04-01-2027 08:00 04-01-2027 08:00 Kok 0 0\n", &v) == 0);
    return 0;
}

// Tester beregning af uge ved overgangen til et nyt år.
static int test_uge(void) {
    int aar, uge;
    CHECK(vagtplan_uge(dato(1, 8, 0), &aar, &uge) == 1);
    CHECK(aar == 2026 && uge == 53);
    CHECK(vagtplan_uge(dato(4, 8, 0), &aar, &uge) == 1);
    CHECK(aar == 2027 && uge == 1);
    return 0;
}

//Testene bruger kun deres egen mappe under CMake-buildmappen.
static int skriv_testfil(const char *sti, const char *indhold) {
    FILE *fil = fopen(sti, "w");
    if (fil == NULL) {
        return 0;
    }
    int ok = fputs(indhold, fil) != EOF;
    return fclose(fil) == 0 && ok;
}

// Tester at sidste uges vagtplan indlæses, og at en fil med samme
// ugenummer fra et andet år ikke bruges som historik.
static int test_historikfil(void) {
    vagt_t aktuelle[] = {vagt(1, 11, 8, 16)};
    vagt_t tidligere[MAX_VAGTER];
    int fundet;

    CHECK(skriv_testfil("../src/vagtplaner/gammel_vagtplan_1.txt",
                       "1 04-01-2027 08:00 04-01-2027 16:00 Kok 1 0\n"));
    CHECK(indlaes_tidligere_vagter(aktuelle, 1, tidligere, MAX_VAGTER, &fundet) == 1);
    CHECK(fundet == 1 && tidligere[0].medarbejder_id == 1);
    CHECK(skriv_testfil("../src/vagtplaner/gammel_vagtplan_1.txt",
                       "1 02-01-2026 08:00 02-01-2026 16:00 Kok 1 0\n"));
    CHECK(indlaes_tidligere_vagter(aktuelle, 1, tidligere, MAX_VAGTER, &fundet) == 0);
    CHECK(fundet == 0);
    return 0;
}

// Opretter isolerede testdata med to medarbejdere og tre vagter.
// Parameteren bestemmer, om vagterne er ledige eller allerede tildelt.
static int testdata_algoritmer(int tildelt) {
    // Tildelte timer skal svare til vagterne, som hvis Greedy havde gemt dem.
    if (!skriv_testfil("../src/medarbejder.txt",
                       tildelt ?
                       "1 Anna 20 Kok 8 24 0\n2 Bo 20 Kok 16 0 0\n" :
                       "1 Anna 20 Kok 8 0 0\n2 Bo 20 Kok 16 0 0\n")) {
        return 0;
    }
    return skriv_testfil("../src/vagtplaner/vagter.txt",
        tildelt ?
        "1 04-01-2027 08:00 04-01-2027 16:00 Kok 1 0\n"
        "2 05-01-2027 08:00 05-01-2027 16:00 Kok 1 0\n"
        "3 06-01-2027 08:00 06-01-2027 16:00 Kok 1 0\n" :
        "1 04-01-2027 08:00 04-01-2027 16:00 Kok 0 0\n"
        "2 05-01-2027 08:00 05-01-2027 16:00 Kok 0 0\n"
        "3 06-01-2027 08:00 06-01-2027 16:00 Kok 0 0\n");
}

// Kontrollerer de gemte vagter, begrænsninger og medarbejdernes timer
// samt at den forventede slutomkostning er 0.
static int kontroller_algoritmer(void) {
    medarbejder_t m[MAX_MEDARBEJDER];
    vagt_t vagter[MAX_VAGTER];
    CHECK(indlaes_medarbejdere(m) == 2);
    CHECK(indlaes_vagter(vagter, MAX_VAGTER) == 3);
    int timer[2] = {0, 0};
    for (int i = 0; i < 3; i++) {
        int id = vagter[i].medarbejder_id;
        CHECK(id == 1 || id == 2);
        CHECK(kan_tildeles(m[id - 1], vagter[i], vagter, 3, NULL, 0, 0) == 1);
        timer[id - 1] += 8;
    }
    CHECK(timer[0] == 8 && timer[1] == 16);
    CHECK(m[0].tildelteTimer == timer[0] && m[1].tildelteTimer == timer[1]);
    CHECK(naesten_ens(historisk_omkostning(m, 2), 0));
    return 0;
}

// Kører Greedy på en lille vagtplan og kontrollerer resultatet.
static int test_greedy(void) {
    CHECK(testdata_algoritmer(0));
    CHECK(greedy_algoritme() == 1);
    return kontroller_algoritmer();
}

// Kører Local Search på en bevidst skæv vagtfordeling og
// kontrollerer, at den forventede forbedring er opnået.
static int test_local_search(void) {
    CHECK(testdata_algoritmer(1));
    local_search_algoritme();
    // Før optimering er alle 24 timer tildelt Anna; efter skal begge have deres ønskede timer.
    return kontroller_algoritmer();
}

// Vælger den testfunktion, hvis navn CTest sender som argument.
// Returværdien 0 betyder bestået, mens 1 betyder fejlet.
int main(int argc, char *argv[]) {
    const struct {
        const char *navn;
        int (*funktion)(void);
    } tests[] = {
        {"rolle", test_rolle},
        {"alder", test_alder},
        {"overlap", test_overlap},
        {"hviletid", test_hviletid},
        {"fridoegn", test_fridoegn},
        {"tildeling", test_tildeling},
        {"historisk_hviletid", test_historisk_hviletid},
        {"fairness", test_fairness},
        {"prioritering", test_prioritering},
        {"historisk_afvigelse", test_historisk_afvigelse},
        {"filformat", test_filformat},
        {"varighed", test_varighed},
        {"uge", test_uge},
        {"greedy", test_greedy},
        {"local_search", test_local_search},
        {"historikfil", test_historikfil}
    };

    if (argc != 2) {
        fprintf(stderr, "Angiv navnet på testen.\n");
        return 1;
    }

    for (size_t i = 0; i < sizeof(tests) / sizeof(tests[0]); i++) {
        if (strcmp(argv[1], tests[i].navn) == 0) {
            return tests[i].funktion();
        }
    }

    fprintf(stderr, "Ukendt test: %s\n", argv[1]);
    return 1;
}
