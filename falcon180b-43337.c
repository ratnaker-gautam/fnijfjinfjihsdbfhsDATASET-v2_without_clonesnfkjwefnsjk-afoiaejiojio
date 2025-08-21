//Falcon-180B DATASET v1.0 Category: Classical Circuit Simulator ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <complex.h>
#include <math.h>

#define PI 3.14159265358979323846

typedef struct {
    double value;
    double time;
} Signal;

typedef struct {
    double value;
    double time;
    Signal* next;
} SignalList;

void add_signal(SignalList** head, double value, double time) {
    SignalList* new_node = (SignalList*)malloc(sizeof(SignalList));
    new_node->value = value;
    new_node->time = time;
    new_node->next = *head;
    *head = new_node;
}

void print_signals(SignalList* head) {
    while (head!= NULL) {
        printf("%.4f %.4f\n", head->value, head->time);
        head = head->next;
    }
}

void circuit(double* input_signals, int num_inputs, double* output_signals, int num_outputs, double dt) {
    // Add your circuit logic here
}

int main() {
    double input_signals[3] = {1.0, 2.0, 3.0};
    double output_signals[2] = {0.0, 0.0};
    int num_inputs = 3;
    int num_outputs = 2;
    double dt = 0.001;

    SignalList* input_list = NULL;
    SignalList* output_list = NULL;

    for (int i = 0; i < num_inputs; i++) {
        add_signal(&input_list, input_signals[i], 0.0);
    }

    circuit(input_signals, num_inputs, output_signals, num_outputs, dt);

    for (int i = 0; i < num_outputs; i++) {
        add_signal(&output_list, output_signals[i], 0.0);
    }

    printf("Input signals:\n");
    print_signals(input_list);

    printf("\nOutput signals:\n");
    print_signals(output_list);

    return 0;
}