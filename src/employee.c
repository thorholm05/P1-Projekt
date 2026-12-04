#include <stdio.h>
#include "employee.h"
#include "types.h"

void rediger_medarbejder() {
    int rediger_valg;
    switch (rediger_valg) {
        case 1:
            rediger_information();
            break;

        case 2:
            slet_medarbejder();
            break;

        case 0:
            break;
    }
}

void information_om_medarbejdere() {

}

void indtast_info();

void rediger_information();
void slet_medarbejder();
void vaelg_information();

