//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 1000
#define MAX_CONNECTIONS 10000
#define PI 3.14159265358979323846

typedef struct {
    char name[20];
    double value;
} Component;

typedef struct {
    int from;
    int to;
    double resistance;
} Connection;

int num_components = 0;
int num_connections = 0;
Component components[MAX_COMPONENTS];
Connection connections[MAX_CONNECTIONS];

void add_component(char* name, double value) {
    components[num_components].name[0] = '\0';
    strcpy(components[num_components].name, name);
    components[num_components].value = value;
    num_components++;
}

void add_connection(int from, int to, double resistance) {
    connections[num_connections].from = from;
    connections[num_connections].to = to;
    connections[num_connections].resistance = resistance;
    num_connections++;
}

void simulate() {
    int i;
    for (i = 0; i < num_components; i++) {
        printf("Component %s has voltage %lf\n", components[i].name, components[i].value);
    }
}

int main() {
    add_component("Resistor", 100);
    add_component("Capacitor", 0.1);
    add_connection(0, 1, 100);
    simulate();
    return 0;
}