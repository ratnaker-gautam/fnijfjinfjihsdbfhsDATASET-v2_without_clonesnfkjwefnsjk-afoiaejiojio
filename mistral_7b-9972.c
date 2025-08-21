//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

typedef struct {
    double v;
    double i;
} Node;

typedef struct {
    char name[20];
    double r;
    double c;
} ResistorCapacitor;

Node nodes[10];
ResistorCapacitor components[10];
int num_nodes = 0, num_components = 0;

void set_initial_conditions() {
    for (int i = 0; i < num_nodes; i++) {
        nodes[i].v = 0.0;
        nodes[i].i = 0.0;
    }
}

void calculate_voltages() {
    for (int i = 0; i < num_nodes; i++) {
        nodes[i].v = 0.0;
        for (int j = 0; j < num_components; j++) {
            if (components[j].r > 0.0) { // resistor
                double current = (nodes[components[j].name[0] - 'A'].i - nodes[components[j].name[1] - 'A'].i) / components[j].r;
                nodes[components[j].name[0] - 'A'].v += current * components[j].r;
                nodes[components[j].name[1] - 'A'].v -= current * components[j].r;
            } else if (components[j].c > 0.0) { // capacitor
                double charge = nodes[components[j].name[0] - 'A'].i * components[j].c;
                nodes[components[j].name[0] - 'A'].v += charge / components[j].c;
                nodes[components[j].name[1] - 'A'].v += charge / components[j].c;
            }
        }
    }
}

void print_voltages() {
    printf("Voltages:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("Node %c: %f\n", 'A' + i, nodes[i].v);
    }
}

void simulate(char *filename) {
    FILE *fp = fopen(filename, "r");
    char line[100];

    while (fgets(line, sizeof(line), fp) != NULL) {
        if (line[0] == 'N') { // new node
            nodes[num_nodes].i = 0.0;
            nodes[num_nodes].v = 0.0;
            num_nodes++;
        } else if (line[0] == 'R') { // resistor
            sscanf(line, "R %s %s %lf", components[num_components].name, components[num_components + 1].name, &components[num_components].r);
            num_components += 2;
        } else if (line[0] == 'C') { // capacitor
            sscanf(line, "C %s %s %lf", components[num_components].name, components[num_components + 1].name, &components[num_components].c);
            num_components += 2;
        }
    }

    set_initial_conditions();

    for (int i = 0; i < 100; i++) {
        calculate_voltages();
    }

    print_voltages();

    fclose(fp);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <circuit_description_file>\n", argv[0]);
        return 1;
    }

    simulate(argv[1]);

    return 0;
}