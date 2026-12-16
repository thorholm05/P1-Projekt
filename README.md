# P1 - Vagtplanlægning

Projektet er udviklet som en del af P1 på Softwareuddannelsen ved Aalborg Universitet (AAU).

## Om projektet

Projektet omhandler udviklingen af et vagtplanlægningssystem til en restaurant. Formålet er at generere vagtplaner med fokus på fairness, medarbejdernes ønskede arbejdstimer og restaurantens bemandingsbehov under en række begrænsninger.

Programmet er skrevet i C og anvendes gennem en tekstbaseret menu i terminalen. Medarbejdere og vagtplaner gemmes i tekstfiler, så oplysningerne gemmes.

## Funktionalitet

### Medarbejdere

- Oprettelse, visning og sletning af medarbejdere med automatisk tildeling af ID ved oprettelse.
- Registrering af navn, alder, arbejdsrolle, ønskede timer, tildelte timer og historisk afvigelse.
- Redigering af ønskede arbejdstimer og mulighed for at nulstille tildelte timer.
- En medarbejder kan ikke slettes, så længe vedkommende er tildelt en vagt i den aktuelle vagtplan.

### Vagtplaner

- Oprettelse af en ugentlig template med 63 ledige vagter fordelt på syv dage.
- Manuel oprettelse og sletning af vagter med ID, start- og sluttidspunkt, arbejdsrolle og minimumsalder.
- Manuel tildeling og fratildeling af vagter. Medarbejderlisten filtreres efter rolle, og alle begrænsninger kontrolleres inden tildeling.
- Genberegning af medarbejdernes tildelte timer efter manuel tildeling, fratildeling eller sletning af en vagt.
- Visning af aktuelle og tidligere vagtplaner, sorteret efter dato, rolle og starttidspunkt, samt antal ledige og tildelte vagter.
- Arkivering af den aktuelle vagtplan efter dens ISO-ugenummer, uden overskrivning af eksisterende arkiver.
- Automatisk vagttildeling med Greedy efterfulgt af optimering med Local Search.

### Arbejdsroller og begrænsninger

Hver medarbejder har én arbejdsrolle, og hver vagt kræver én bestemt rolle. De mulige roller er rengøring, kok, tjener og opvasker.

Ved tildeling af en vagt kontrolleres følgende krav i [`constraints.c`](src/constraints.c):

| Begrænsning | Beskrivelse |
| --- | --- |
| Rolle | Medarbejderens rolle skal passe til vagtens rolle. |
| Alder | Ved minimumsalder 18 år skal medarbejderen være mindst 18 år. |
| Overlap | En medarbejder må ikke have overlappende vagter. Flere medarbejdere må godt arbejde samtidig. |
| Hviletid | Der skal være mindst 11 timers hvile mellem en medarbejders vagter. |
| Ugentligt fridøgn | Programmet søger perioder med mindst 35 timers sammenhængende frihed, svarende til 11 timers hvile og 24 timers fridøgn. Kontrollen tager også hensyn til placeringen af fridøgn. |

Hviletid, overlap og fridøgn kontrolleres også mod den foregående uges vagter, hvis denne vagtplan findes. Uden historik kan begrænsninger på tværs af den foregående ugegrænse ikke kontrolleres. Et fridøgn, der fortsætter ind i næste uge, skal kontrolleres ved den efterfølgende planlægning.

Vagter skal have en positiv varighed på et helt antal timer. Ønskede arbejdstimer er et mål for fairness og ikke en hård øvre eller nedre grænse for tildelte timer.

## Algoritmer og fairness

### Greedy

[`greedy.c`](src/greedy.c) genererer en indledende vagtplan:

1. Indlæser aktuelle vagter, medarbejdere og eventuelle vagter fra den foregående uge.
2. Nulstiller tildelte timer og eksisterende vagttildelinger samt beregner historisk afvigelse.
3. Gennemgår vagterne i den rækkefølge, de er indlæst.
4. Finder kandidater, som ønsker mere end 0 timer og opfylder alle begrænsninger.
5. Vælger kandidaten med den højeste prioriteringsværdi. Ved lighed vælges det laveste medarbejder-ID.
6. Tildeler vagten og opdaterer medarbejderens timer, så næste prioritering afspejler den nye tildeling.
7. Gemmer den indledende vagtplan og medarbejdernes opdaterede timer.

Hvis der ikke findes en egnet kandidat, forbliver vagten ledig. Greedy ændrer ikke tidligere valg undervejs.

### Local Search

[`local_search.c`](src/local_search.c) forbedrer den indledende vagtplan med Best Neighbor:

1. Indlæser Greedys vagtplan og medarbejdernes allerede gemte tildelte timer. Timetallene forudsættes at stemme overens med vagtplanen.
2. Undersøger mulige overførsler af allerede tildelte vagter til andre medarbejdere, som ønsker timer og opfylder begrænsningerne.
3. Flytter timerne midlertidigt, beregner omkostningen og fortryder prøveændringen.
4. Gennemfører den overførsel, der giver den største reduktion i omkostningen.
5. Gentager, indtil ingen enkelt vagtoverførsel giver en yderligere forbedring.

Programmet viser omkostningen før og efter optimering, antallet af forbedringer og den procentvise reduktion, når startomkostningen er positiv. Local Search foretager ikke samtidige bytter af flere vagter og tildeler ikke ledige vagter. Resultatet er derfor ikke nødvendigvis et globalt optimum.

### Fairness og historik

[`fairness.c`](src/fairness.c) indeholder funktioner til relativ afvigelse, kvadreret afvigelse, minimax, prioritering og samlet omkostning.

Lad `t_i` være medarbejderens ønskede timer, `h_i` de aktuelt tildelte timer, `p_i` timerne i den foregående uges arkiverede plan og `a_i` den fortegnede historiske afvigelse i procent.

For medarbejdere med `t_i > 0` anvendes følgende beregninger:

| Beregning | Formel |
| --- | --- |
| Relativ afvigelse | `abs(h_i - t_i) / t_i * 100` |
| Kvadreret omkostning | `(h_i - t_i)^2 / t_i * 100` |
| Historisk afvigelse | `(p_i - t_i) / t_i * 100` |
| Greedy-prioritet | `(t_i - h_i) / t_i * 100 - a_i` |
| Historisk omkostning pr. medarbejder | `(h_i - t_i + a_i / 100 * t_i)^2 / t_i * 100` |

Minimax finder den største relative afvigelse blandt medarbejderne. Local Search anvender summen af de individuelle historiske omkostninger som omkostningsfunktion. Kvadreringen giver større vægt til store afvigelser. Medarbejdere med 0 ønskede timer bidrager ikke til omkostningen og vælges ikke som modtagere i den automatiske planlægning.

Den historiske afvigelse er negativ, hvis medarbejderen fik for få timer, og positiv, hvis medarbejderen fik for mange. Greedy øger dermed prioriteten for medarbejdere, der fik for få timer i sidste uge. Local Search medregner den historiske afvigelse i omkostningen.

Hvis den foregående uges plan ikke findes, sættes den historiske afvigelse til 0. Historikken beregnes ud fra arkiverede vagter og medarbejdernes nuværende ønskede timer, da de tidligere ønskede timer ikke gemmes separat.

## Filstruktur

| Fil eller mappe | Formål |
| --- | --- |
| `src/main.c` | Programmets start, UTF-8-indstilling på Windows og åbning af hovedmenuen. |
| `src/menu.c` | Menuer og fælles validering af talinput. |
| `src/employee.c` | Oprettelse, visning, redigering og sletning af medarbejdere. |
| `src/schedule.c` | Oprettelse, sletning, tildeling, fratildeling, visning og arkivering af vagter samt opdatering af timer. |
| `src/constraints.c` | Kontrol af rolle, alder, overlap, hviletid og fridøgn. |
| `src/fairness.c` | Afvigelser, prioritering, minimax og omkostningsfunktioner. |
| `src/greedy.c` | Generering af den indledende vagtplan. |
| `src/local_search.c` | Optimering med Best Neighbor. |
| `src/automatic_schedule.c` | Kører Greedy og derefter Local Search, hvis Greedy lykkes. |
| `src/template.c` | Genererer en uges faste restaurantvagter. |
| `src/file_handler.c` | Lagring, indlæsning af data, ugenumre og historik. |
| `src/todo.c` | Udviklingsnoter. |
| `include/types.h` | Fælles structs for medarbejdere og vagter. |
| Øvrige `.h`-filer i `include/` | Funktionsdeklarationer og konstanter. |
| `src/medarbejder.txt` | Gemte medarbejderoplysninger. |
| `src/vagtplaner/` | Aktuel vagtplan og arkiverede vagtplaner. |
| `tests/test_p1.c` | Automatiserede unit- og integrationstests. |
| `CMakeLists.txt` | Konfiguration af kompilering og CTest. |
| `README.md` | Beskrivelse af projektet. |

## Lagring af data

| Datafil | Indhold |
| --- | --- |
| `src/medarbejder.txt` | ID, navn, alder, rolle, ønskede timer, tildelte timer og historisk afvigelse. |
| `src/vagtplaner/vagter.txt` | Vagt-ID, startdato og -tid, slutdato og -tid, rolle, medarbejder-ID og minimumsalder. |
| `src/vagtplaner/gammel_vagtplan_<ugenummer>.txt` | Arkiveret vagtplan. |

Eksempel på medarbejderdata:

```text
1 Anna 20 Kok 20 16 -10.00
```

Eksempel på en ledig vagt med minimumsalder 18 år:

```text
1 04-01-2027 12:00 04-01-2027 23:00 Kok 0 18
```

Medarbejder-ID 0 betyder, at vagten er ledig. Minimumsalder 0 betyder, at der ikke er angivet et særligt alderskrav. Ældre vagtlinjer uden minimumsalder læses med værdien 0.

Ved redigering og sletning benyttes midlertidige tekstfiler. Ved arkivering beregnes medarbejdernes timer og historiske afvigelse, og vagtplanen gemmes under sit ISO-ugenummer. Arkivets datoer kontrolleres ved indlæsning af historik, da filnavnet ikke indeholder årstal.

## Validering af brugerinput

Programmet anvender blandt andet `scanf()`, `getchar()` og fælles hjælpefunktioner til validering af menuvalg, tal, navne, roller og øvrige brugeroplysninger. Alder ved oprettelse skal være mellem 1 og 120 år, og ønskede timer mellem 0 og 168 pr. uge.

Navne skal være ét ord og højst 49 bytes, da medarbejderfilen bruger mellemrum som separator. Almindelige bogstaver, danske bogstaver og visse latinske accenttegn understøttes sammen med bindestreg og apostrof mellem bogstaver. Ved manuel oprettelse af vagter kontrolleres kalenderdatoer, klokkeslæt, rækkefølgen af start og slut samt varighed i hele timer.

## Kørsel af programmet

### Krav

- C17-kompatibel C-compiler.
- CMake 3.20 eller nyere.
- Git til kloning af projektet.

Projektet kan åbnes i eksempelvis CLion på Windows eller macOS.

### Kørsel i CLion

1. Klon repositoryet, og åbn projektmappen i CLion.
2. Genindlæs CMake-projektet, hvis nødvendigt.
3. Vælg CMake-målet `P1_Projekt` og kør programmet.
4. Sørg for, at programmets arbejdsmappe er en mappe direkte under projektets rod, eksempelvis `cmake-build-debug/`, da programmet benytter relative stier som `../src/medarbejder.txt`.

### Kørsel fra terminal

Kør følgende fra den mappe, hvor projektet skal klones:

```sh
git clone https://github.com/thorholm05/P1-Projekt.git
cd P1-Projekt
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug
cd cmake-build-debug
```

På macOS/Linux med en single-config generator:

```sh
./P1_Projekt
```

På Windows i PowerShell med en single-config generator:

```powershell
.\P1_Projekt.exe
```

Ved en multi-config generator kan den eksekverbare fil ligge i en undermappe som `Debug/`. Behold arbejdsmappe i buildmappen. Hvis CMake ikke findes i terminalens PATH, kan CLions indbyggede CMake benyttes.

### Brug af programmet

1. Opret medarbejdere eller anvend medarbejderne i den eksisterende tekstfil.
2. Vælg `Vagtplan > Hent template` og angiv ugenummer. Hvis en plan allerede findes, kan den arkiveres, eller oprettelsen annulleres.
3. Vælg `Vagtplan > Opret automatisk vagtplan` for at køre Greedy og Local Search.
4. Vælg `Se aktuel vagtplan` for at gennemgå resultatet, og anvend eventuelt `Rediger vagter`.
5. Arkiver den færdige vagtplan, så den kan bruges som historik i næste uge.

## Automatiserede tests

Projektet indeholder 16 CTest-tests i [`tests/test_p1.c`](tests/test_p1.c), uden eksterne testbiblioteker.

| Område | Tests |
| --- | --- |
| Begrænsninger | `rolle`, `alder`, `overlap`, `hviletid`, `fridoegn`, `tildeling`, `historisk_hviletid` |
| Fairness | `fairness`, `prioritering`, `historisk_afvigelse` |
| Filhåndtering | `filformat`, `varighed`, `uge`, `historikfil` |
| Algoritmer | `greedy`, `local_search` |

Kør alle tests fra projektets rod:

```sh
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug
ctest --test-dir cmake-build-debug --output-on-failure
```

Kør kun Greedy-testen:

```sh
ctest --test-dir cmake-build-debug -R "^greedy$" --output-on-failure
```

Ved en multi-config generator angives den relevante konfiguration med eksempelvis `-C Debug` til CTest. Testene kan også køres via CTest-konfigurationen i CLion. Ved fejl viser `CHECK()` den fejlede betingelse og linjenummeret.

Integrationstestene bruger separate testfiler under buildmappens `ctest-data/`, så de ikke ændrer projektets almindelige medarbejder- og vagtplanfiler. Menuer og brugerinput skal desuden testes manuelt.

## Afgrænsninger

- Programmet planlægger én ISO-uge ad gangen, og templaten er fastlagt til uge 1 til 52 i 2027.
- Den automatiske planlægning anvender arrays med kapacitet til 50 medarbejdere og 500 vagter.
- Arkivfilnavne indeholder kun ugenummer. Arkiver for samme ugenummer i forskellige år kan derfor ikke eksistere samtidig med det nuværende navnesystem.
- Der er ikke garanti for, at alle vagter kan besættes, eller at den fundne vagtplan er globalt optimal.
- Medarbejdernes individuelle tilgængelighed og særskilte maksimale/minimale arbejdstimer er ikke implementeret som begrænsninger.

## Teknologier

- C (C17)
- CMake og CTest
- Git og GitHub

## Status

Medarbejder- og vagthåndtering, Greedy, Local Search, fairness, historik, begrænsninger og automatiserede tests er implementeret. Kildekoden er kommenteret på dansk. Programmet er en prototype udviklet som en del af et studieprojekt, ikke et færdigt kommercielt vagtplansystem.

## Uddannelse

- **Universitet:** Aalborg Universitet
- **Uddannelse:** Software
- **Semester:** 1. semester
- **Projekt:** P1
- **År:** 2026
