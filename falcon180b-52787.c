//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MODULES 10

typedef struct {
    char name[20];
    int state;
} Module;

int moduleCount = 0;
Module modules[MAX_MODULES];

void addModule(char* name) {
    strcpy(modules[moduleCount].name, name);
    modules[moduleCount].state = 0;
    moduleCount++;
}

void toggleModule(char* name) {
    int i;
    for(i=0; i<moduleCount; i++) {
        if(strcmp(modules[i].name, name) == 0) {
            modules[i].state =!modules[i].state;
            printf("%s toggled to %s\n", name, modules[i].state? "on" : "off");
            break;
        }
    }
}

void printModuleState(char* name) {
    int i;
    for(i=0; i<moduleCount; i++) {
        if(strcmp(modules[i].name, name) == 0) {
            printf("%s is %s\n", name, modules[i].state? "on" : "off");
            break;
        }
    }
}

int main() {
    addModule("Living Room Lights");
    addModule("Kitchen Lights");
    addModule("Bedroom Lights");

    toggleModule("Living Room Lights");
    toggleModule("Kitchen Lights");

    printModuleState("Living Room Lights");
    printModuleState("Kitchen Lights");

    return 0;
}