//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_COMPONENTS 100

typedef struct {
    char name[20];
    double value;
    int num_connections;
    struct component *connections[MAX_COMPONENTS];
} component;

typedef struct {
    int num_components;
    component components[MAX_COMPONENTS];
} circuit;

void create_component(circuit *c, char *name) {
    int i;
    for (i = 0; i < c->num_components; i++) {
        if (strcmp(c->components[i].name, name) == 0) {
            printf("Error: Component %s already exists.\n", name);
            return;
        }
    }
    c->components[c->num_components].name[0] = '\0';
    strcat(c->components[c->num_components].name, name);
    c->num_components++;
}

void connect_components(circuit *c, char *c1, char *c2) {
    int i, j;
    for (i = 0; i < c->num_components; i++) {
        if (strcmp(c->components[i].name, c1) == 0) {
            for (j = 0; j < c->components[i].num_connections; j++) {
                if (c->components[i].connections[j] == NULL) {
                    c->components[i].connections[j] = &c->components[c->num_components - 1];
                    c->components[c->num_components - 1].num_connections++;
                    return;
                }
            }
        }
    }
    printf("Error: Component %s not found.\n", c1);
}

void simulate_circuit(circuit *c) {
    int i, j;
    double total_current = 0;
    for (i = 0; i < c->num_components; i++) {
        if (c->components[i].num_connections == 0) {
            printf("Error: Component %s has no connections.\n", c->components[i].name);
            exit(1);
        }
        total_current += c->components[i].value;
    }
    printf("Total current: %g\n", total_current);
}

int main() {
    circuit c;
    c.num_components = 0;
    create_component(&c, "R1");
    create_component(&c, "R2");
    create_component(&c, "R3");
    connect_components(&c, "R1", "R2");
    connect_components(&c, "R2", "R3");
    simulate_circuit(&c);
    return 0;
}