#ifndef TYPES_H
#define TYPES_H

typedef struct {
    int id;
    char navn[50];
    int alder;
    char rolle[30];
    int oenskedeTimer;
    int tildelteTimer;
} medarbejder_t;

#endif