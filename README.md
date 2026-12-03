# P1 - Vagtplanlægning

Projektet er udviklet som en del af P1 på Softwareuddannelsen ved Aalborg Universitet (AAU).

## Om projektet

Projektet omhandler udviklingen af et vagtplanlægningssystem, der genererer vagtplaner med fokus på fairness, medarbejdernes ønsker og arbejdspladsens krav.

## Funktionalitet

- Generering af vagtplaner
- Håndtering af medarbejdere og arbejdsroller
- Håndtering af ønsker og begrænsninger
- Optimering af retfærdighed i vagtfordelingen

## Filstruktur

Filerne er opdelt efter deres planlagte ansvarsområder.

| Fil | Formål |
| --- | --- |
| `src/main.c` | Programmets start og overordnede forløb. |
| `src/employee.c` | Håndtering af medarbejdere og arbejdsroller. |
| `src/schedule.c` | Håndtering af vagter og vagtplaner. |
| `src/constraints.c` | Kontrol af krav og begrænsninger. |
| `src/fairness.c` | Beregning af afvigelser, prioritering og fairness. |
| `src/greedy.c` | Generering af den indledende vagtplan. |
| `src/local_search.c` | Optimering af den genererede vagtplan. |
| `src/file_handler.c` | Indlæsning og lagring af data og vagtplaner. |
| `src/menu.c` | Brugergrænseflade og brugerinput. |
| `include/types.h` | Fælles structs og datatyper. |
| Øvrige `.h`-filer i `include/` | Funktionsdeklarationer for de tilsvarende moduler. |
| `CMakeLists.txt` | Konfiguration af kompilering og projektstruktur. |
| `README.md` | Beskrivelse af projektet og dets struktur. |

## Teknologier

- C
- CMake
- Git og GitHub

## Uddannelse

- **Universitet:** Aalborg Universitet
- **Uddannelse:** Software
- **Semester:** 1. semester
- **Projekt:** P1
- **År:** 2026
