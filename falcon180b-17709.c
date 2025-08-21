//Falcon-180B DATASET v1.0 Category: Data structures visualization ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define surrealistic data structures
typedef struct {
    int value;
    char *name;
} surreal_int;

typedef struct {
    double value;
    char *name;
} surreal_float;

// Function prototypes
void surreal_int_print(surreal_int *sint);
void surreal_float_print(surreal_float *sfloat);

// Main function
int main() {
    // Initialize surreal integers
    surreal_int int_data[5];
    int_data[0].value = 42;
    int_data[0].name = "Answer";
    int_data[1].value = 13;
    int_data[1].name = "Unlucky";
    int_data[2].value = 69;
    int_data[2].name = "Nice";
    int_data[3].value = 420;
    int_data[3].name = "Blaze it";
    int_data[4].value = 666;
    int_data[4].name = "Satan";

    // Initialize surreal floats
    surreal_float float_data[5];
    float_data[0].value = 3.14;
    float_data[0].name = "Pi";
    float_data[1].value = 2.718;
    float_data[1].name = "Euler";
    float_data[2].value = 4.20;
    float_data[2].name = "High";
    float_data[3].value = 1.618;
    float_data[3].name = "Phi";
    float_data[4].value = 0.69;
    float_data[4].name = "Nice";

    // Print surreal integers
    for (int i = 0; i < 5; i++) {
        surreal_int_print(&int_data[i]);
    }

    // Print surreal floats
    for (int i = 0; i < 5; i++) {
        surreal_float_print(&float_data[i]);
    }

    return 0;
}

// Print surreal integer
void surreal_int_print(surreal_int *sint) {
    printf("Surreal Integer: %d (%s)\n", sint->value, sint->name);
}

// Print surreal float
void surreal_float_print(surreal_float *sfloat) {
    printf("Surreal Float: %.2f (%s)\n", sfloat->value, sfloat->name);
}