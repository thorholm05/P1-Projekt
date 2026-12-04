#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "employee.h"
#include "types.h"
#include "file_handler.h"

void opret_medarbejder(medarbejder_t ny) {
    FILE* medarbejder_file = fopen("medarbejder.txt", "w");

    if (medarbejder_file == NULL) {
        printf("Filen kunne ikke aabnes. \n");
        exit(EXIT_FAILURE);
    }

    fclose(medarbejder_file);

}



