#ifndef INPUT_H
#define INPUT_H

// Returnerer 1 ved gyldigt input og 0 ved afsluttet input (EOF).
int laes_tal(int *tal, int min, int max);
int laes_navn(char navn[50]);
int laes_dato(int *dag, int *maaned, int *aar);
int laes_tid(int *time, int *minut);

#endif
