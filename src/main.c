#include "menu.h"

#ifdef _WIN32
#include <windows.h>
#endif

// Programmets startpunkt. Åbner hovedmenuen efter eventuel
// indstilling af UTF-8 i Windows-konsollen.
int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif

    hovedMenu();
    return 0;
}
