#ifndef TYPES_H
#define TYPES_H
#include <time.h>

typedef struct {
    int id;
    char navn[50];
    int alder;
    char rolle[30];
    int oenskedeTimer;
    int tildelteTimer;
} medarbejder_t;

typedef struct {
    int id;
    struct tm start;
    struct tm slut;
    char rolle[30];
    int minimumsalder;
    int medarbejder_id;
} vagt_t;

#endif