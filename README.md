# P1 - Vagtplanlægning

Projektet er udviklet som en del af P1 på Softwareuddannelsen ved Aalborg Universitet (AAU).

## Om projektet

Projektet omhandler udviklingen af et vagtplanlægningssystem til en restaurant. Formålet er at generere vagtplaner med fokus på fairness, medarbejdernes ønskede arbejdstimer og arbejdspladsens krav.

Programmet er skrevet i C og betjenes gennem en tekstbaseret menu. Medarbejdere og vagtplaner gemmes i tekstfiler.

## Funktionalitet

### Medarbejdere

- Oprettelse, visning og sletning af medarbejdere.
- Automatisk tildeling af medarbejder-ID ved oprettelse.
- Registrering af navn, alder, arbejdsrolle, ønskede og tildelte timer.
- Redigering af medarbejdernes ønskede arbejdstimer.

### Vagtplaner

- Oprettelse og sletning af vagter med ID, start- og sluttidspunkt samt påkrævet arbejdsrolle.
- Manuel tildeling og fratildeling af vagter.
- Visning af medarbejdere med den påkrævede rolle ved manuel tildeling.
- Visning af den aktuelle vagtplan, sorteret efter dato, rolle og starttidspunkt.
- Oversigt over antal vagter, ledige vagter og tildelte vagter.
- Arkivering af den aktuelle vagtplan under et valgt ugenummer og visning af tidligere vagtplaner.
- Automatisk vagttildeling ved hjælp af den foreløbige Greedy-algoritme.

### Arbejdsroller og constraints

Hver medarbejder har én arbejdsrolle, og hver vagt kræver én bestemt rolle. De mulige roller er rengøring, kok, tjener og opvasker.

Ved tildeling af en vagt kontrolleres følgende krav i `constraints.c`:

- Medarbejderens rolle skal passe til vagtens rolle.
- Medarbejderens vagter må ikke overlappe.
- Der skal være mindst 11 timers hviletid mellem medarbejderens vagter.

## Algoritmer og fairness

**Greedy:** Gennemgår vagterne og tildeler i den nuværende version den første medarbejder, der opfylder de implementerede constraints. Prioritering efter fairness og håndtering af situationer uden egnede medarbejdere mangler endnu.

**Local Search:** Skal efter planen forbedre den indledende vagtplan ved at ændre vagttildelinger og vurdere resultatet ud fra en omkostningsfunktion. Algoritmen er endnu ikke implementeret.

**Fairness:** Beregner en medarbejders omkostning ud fra den kvadrerede forskel mellem ønskede og tildelte timer, divideret med de ønskede timer og ganget med 100. Modulet indeholder også en minimax-funktion, der finder den største individuelle omkostning. Beregningerne er endnu ikke integreret i den automatiske vagttildeling.

## Filstruktur

| Fil eller mappe | Formål |
| --- | --- |
| `src/main.c` | Programmets start, UTF-8-indstilling på Windows og åbning af hovedmenuen. |
| `src/menu.c` | Hovedmenu, vagtplansmenu, medarbejdermenu og brugerinput. |
| `src/employee.c` | Oprettelse, visning, redigering og sletning af medarbejdere. |
| `src/schedule.c` | Oprettelse, sletning, tildeling, fratildeling, visning og arkivering af vagter. |
| `src/constraints.c` | Kontrol af arbejdsroller, overlappende vagter og hviletid. |
| `src/fairness.c` | Beregning af kvadreret afvigelse og minimax. |
| `src/greedy.c` | Foreløbig automatisk tildeling af vagter. |
| `src/local_search.c` | Reserveret til optimering af vagtplanen med Local Search. |
| `src/automatic_schedule.c` | Samler den automatiske vagtplanlægning og kalder aktuelt Greedy. |
| `src/file_handler.c` | Lagring af nye medarbejdere og vagter samt indlæsning af data i arrays. |
| `src/todo.c` | Noter om resterende udviklingsopgaver. |
| `include/types.h` | Fælles structs for medarbejdere og vagter. |
| Øvrige `.h`-filer i `include/` | Funktionsdeklarationer og konstanter for de tilsvarende moduler. |
| `src/medarbejder.txt` | Gemte medarbejderoplysninger. |
| `src/vagtplaner/` | Mappe til aktuelle og tidligere vagtplaner (skal findes lokalt). |
| `CMakeLists.txt` | Konfiguration af kompilering og projektstruktur. |
| `README.md` | Beskrivelse af projektet og dets struktur. |

## Lagring af data

| Datafil | Indhold |
| --- | --- |
| `src/medarbejder.txt` | ID, navn, alder, rolle, ønskede timer og tildelte timer. |
| `src/vagtplaner/vagter.txt` | Aktuel vagtplan med vagt-ID, start- og sluttidspunkt, rolle og medarbejder-ID. |
| `src/vagtplaner/gammel_vagtplan_<ugenummer>.txt` | Arkiveret vagtplan for det valgte ugenummer. |

Ved redigering og sletning benyttes midlertidige tekstfiler. En ledig vagt har medarbejder-ID 0. Ved arkivering kopieres den aktuelle vagtplan til en historisk fil, hvorefter den aktuelle fil slettes.

## Kørsel af programmet

Projektet kræver en C17-kompatibel compiler og CMake 3.20 eller nyere.

1. Klon repositoryet, og åbn projektet i eksempelvis CLion.
2. Opret mappen `src/vagtplaner/`, hvis den ikke allerede findes. Opret eventuelt en tom `vagter.txt` i mappen inden første kørsel.
3. Byg og kør CMake-målet `P1_Projekt`.
4. Sørg for, at programmets arbejdsmappe er en mappe direkte under projektets rod, eksempelvis `cmake-build-debug/`, da programmet benytter relative filstier som `../src/`.

## Teknologier

- C (C17)
- CMake
- Git og GitHub

## Status

Projektet er under udvikling. Fairness-baseret prioritering i Greedy, Local Search, opdatering af tildelte timer i forbindelse med vagttildeling og automatiserede tests er endnu ikke færdigimplementeret.

## Uddannelse

- **Universitet:** Aalborg Universitet
- **Uddannelse:** Software
- **Semester:** 1. semester
- **Projekt:** P1
- **År:** 2026
