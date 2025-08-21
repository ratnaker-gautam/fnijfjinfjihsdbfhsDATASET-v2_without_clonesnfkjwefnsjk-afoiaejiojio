//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>
#include <stdbool.h>

#define MAX_INPUTS 16
#define MAX_OUTPUTS 16
#define MAX_GATES 128

typedef struct {
    char name[32];
    int num_inputs;
    int num_outputs;
    int *inputs;
    int *outputs;
    int (*func)(int *, int);
} gate;

gate gates[MAX_GATES];
int num_gates = 0;

int and_gate(int *inputs, int num_inputs) {
    int i;
    for (i = 0; i < num_inputs; i++) {
        if (!inputs[i]) {
            return 0;
        }
    }
    return 1;
}

int or_gate(int *inputs, int num_inputs) {
    int i;
    for (i = 0; i < num_inputs; i++) {
        if (inputs[i]) {
            return 1;
        }
    }
    return 0;
}

int xor_gate(int *inputs, int num_inputs) {
    int i;
    int count = 0;
    for (i = 0; i < num_inputs; i++) {
        count += inputs[i];
    }
    return count % 2;
}

int not_gate(int *inputs, int num_inputs) {
    return !inputs[0];
}

int nand_gate(int *inputs, int num_inputs) {
    return !and_gate(inputs, num_inputs);
}

int nor_gate(int *inputs, int num_inputs) {
    return !or_gate(inputs, num_inputs);
}

int xnor_gate(int *inputs, int num_inputs) {
    return !xor_gate(inputs, num_inputs);
}

int main(int argc, char **argv) {
    int i, j;
    char line[1024];
    FILE *fp;

    if (argc != 2) {
        fprintf(stderr, "Usage: %s <circuit file>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("fopen");
        return 1;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        char *token;
        gate *gate;

        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }

        gate = &gates[num_gates++];
        strcpy(gate->name, token);

        token = strtok(NULL, " ");
        gate->num_inputs = atoi(token);

        token = strtok(NULL, " ");
        gate->num_outputs = atoi(token);

        gate->inputs = malloc(sizeof(int) * gate->num_inputs);
        gate->outputs = malloc(sizeof(int) * gate->num_outputs);

        for (i = 0; i < gate->num_inputs; i++) {
            token = strtok(NULL, " ");
            gate->inputs[i] = atoi(token);
        }

        for (i = 0; i < gate->num_outputs; i++) {
            token = strtok(NULL, " ");
            gate->outputs[i] = atoi(token);
        }

        token = strtok(NULL, " ");
        if (strcmp(token, "and") == 0) {
            gate->func = and_gate;
        } else if (strcmp(token, "or") == 0) {
            gate->func = or_gate;
        } else if (strcmp(token, "xor") == 0) {
            gate->func = xor_gate;
        } else if (strcmp(token, "not") == 0) {
            gate->func = not_gate;
        } else if (strcmp(token, "nand") == 0) {
            gate->func = nand_gate;
        } else if (strcmp(token, "nor") == 0) {
            gate->func = nor_gate;
        } else if (strcmp(token, "xnor") == 0) {
            gate->func = xnor_gate;
        } else {
            fprintf(stderr, "Unknown gate type: %s\n", token);
            return 1;
        }
    }

    fclose(fp);

    for (i = 0; i < num_gates; i++) {
        gate *gate = &gates[i];
        int *inputs = malloc(sizeof(int) * gate->num_inputs);
        for (j = 0; j < gate->num_inputs; j++) {
            inputs[j] = 0;
        }
        int output = gate->func(inputs, gate->num_inputs);
        printf("%s: %d\n", gate->name, output);
        free(inputs);
    }

    return 0;
}