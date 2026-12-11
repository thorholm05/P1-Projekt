#ifndef MENU_H
#define MENU_H



// Fjerner resten af inputlinjen og tjekker for ekstra tegn.
int ryd_input(void);
int laes_tal(int *tal, int min, int max);

void hovedMenu(void);
void vagtplanMenu(void);
void medarbejderMenu(void);

#endif
