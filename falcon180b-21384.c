//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NODES 10
#define COMPONENTS 5

typedef struct {
    int type;
    int node1;
    int node2;
    float value;
} component;

component components[COMPONENTS];
float nodes[NODES];

void init() {
    for(int i=0; i<COMPONENTS; i++) {
        components[i].type = rand() % 2; // 0 for resistor, 1 for capacitor
        components[i].node1 = rand() % NODES;
        components[i].node2 = rand() % NODES;
        components[i].value = rand() % 100; // random value between 0 and 100
    }
}

void evaluate() {
    for(int i=0; i<COMPONENTS; i++) {
        if(components[i].type == 0) { // resistor
            nodes[components[i].node1] = nodes[components[i].node2] - components[i].value;
            nodes[components[i].node2] = nodes[components[i].node1] + components[i].value;
        } else { // capacitor
            nodes[components[i].node1] += nodes[components[i].node2] - components[i].value;
            nodes[components[i].node2] += nodes[components[i].node1] - components[i].value;
        }
    }
}

int main() {
    srand(time(NULL));
    init();

    while(1) {
        evaluate();
        for(int i=0; i<NODES; i++) {
            printf("%d: %.2f\n", i, nodes[i]);
        }
        sleep(1);
    }

    return 0;
}