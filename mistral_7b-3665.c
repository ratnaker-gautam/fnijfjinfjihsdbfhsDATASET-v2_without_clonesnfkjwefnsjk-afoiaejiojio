//MISTRAL-7B DATASET v1.0 Category: Classical Circuit Simulator ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>

typedef struct {
    double v;
    double i;
} Node;

typedef struct {
    char name[10];
    double r;
    double c;
} Component;

Component resistor = {"R", 1.0, 0.0};
Component capacitor = {"C", 0.0, 1.0/1e-6};

Node voltage_source(Node *node, double voltage) {
    node->v = voltage;
    node->i = 0.0;
    return (Node) { .v = voltage, .i = 0.0 };
}

Node current_source(Node *node, double current) {
    node->i = current;
    node->v = 0.0;
    return (Node) { .v = 0.0, .i = current };
}

Node series_connection(Node a, Node b) {
    Node result;
    result.v = a.v + b.v;
    result.i = a.i + b.i;
    return result;
}

Node parallel_connection(Node a, Node b) {
    Node result;
    double v = a.v == b.v ? a.v : (a.v + b.v)/2;
    double i = a.i + b.i;
    result.v = v;
    result.i = i;
    return result;
}

Node resistor_node(Node in, Component resistor) {
    Node out;
    double voltage_drop = resistor.r * in.i;
    out = voltage_source(&out, in.v - voltage_drop);
    return out;
}

Node capacitor_node(Node in, Component capacitor) {
    Node out;
    double charge = capacitor.c * in.v;
    double current = in.i - charge / capacitor.c;
    out = current_source(&out, current);
    out = parallel_connection(out, voltage_source(&out, in.v));
    return out;
}

int main() {
    Node in = { 0.0, 0.0 };
    Node out = { 0.0, 0.0 };

    Node voltage_source1 = voltage_source(&voltage_source1, 5.0);
    Node resistor1 = resistor_node(series_connection(in, voltage_source1), resistor);
    Node capacitor1 = capacitor_node(resistor1, capacitor);
    out = parallel_connection(out, capacitor1);

    printf("Voltage at output: %lf\n", out.v);
    printf("Current at output: %lf\n", out.i);

    return 0;
}