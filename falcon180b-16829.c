//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 118
#define MAX_NAME_LEN 80
#define MAX_SYMBOL_LEN 3
#define MAX_ATOMIC_NUMBER_LEN 3
#define MAX_ATOMIC_WEIGHT_LEN 6

struct element {
    char name[MAX_NAME_LEN];
    char symbol[MAX_SYMBOL_LEN];
    int atomic_number;
    char atomic_weight[MAX_ATOMIC_WEIGHT_LEN];
};

void generate_table(struct element elements[]) {
    printf("+-----------------+-------------------+-------------------+-------------------+\n");
    printf("| Element Name     | Symbol            | Atomic Number     | Atomic Weight     |\n");
    printf("+-----------------+-------------------+-------------------+-------------------+\n");
    for (int i = 0; i < MAX_ELEMENTS; i++) {
        if (elements[i].name[0]!= '\0') {
            printf("| %-80s | %-3s | %-3d | %-6s |\n", elements[i].name, elements[i].symbol, elements[i].atomic_number, elements[i].atomic_weight);
        }
    }
    printf("+-----------------+-------------------+-------------------+-------------------+\n");
}

int main() {
    struct element elements[MAX_ELEMENTS];
    memset(elements, 0, sizeof(elements));

    // populate table
    strcpy(elements[0].name, "Hydrogen");
    strcpy(elements[0].symbol, "H");
    elements[0].atomic_number = 1;
    strcpy(elements[0].atomic_weight, "1.008");

    strcpy(elements[1].name, "Helium");
    strcpy(elements[1].symbol, "He");
    elements[1].atomic_number = 2;
    strcpy(elements[1].atomic_weight, "4.003");

    //...

    generate_table(elements);

    return 0;
}