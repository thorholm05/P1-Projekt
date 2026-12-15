#include "../include/automatic_schedule.h"

#include "greedy.h"
#include "local_search.h"

void automatisk_vagtplan(void) {

    //TODO: Man kunne indlæse txt filerne til arrays her i stedet for i selve algoritmerne, også give dem videre
    // som parametre i funktionerne i stedet.

    //Først køres greedy algoritmen for at lave en indledende vagtplan
    greedy_algoritme();

    //Derefter kaldes local search algoritmen for at optimerer vagtplanen
    //local_search_algoritme();


}


