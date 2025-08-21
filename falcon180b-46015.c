//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_ELEMENTS 118
#define MAX_NAME_LENGTH 40
#define MAX_SYMBOL_LENGTH 3
#define MAX_ATOMIC_NUMBER_LENGTH 3

typedef struct {
    char name[MAX_NAME_LENGTH];
    char symbol[MAX_SYMBOL_LENGTH];
    int atomic_number;
} Element;

Element elements[NUM_ELEMENTS];

void initialize_elements() {
    int i;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        elements[i].atomic_number = i + 1;
        strncpy(elements[i].symbol, "?? ", MAX_SYMBOL_LENGTH);
        strncpy(elements[i].name, "Unknown Element", MAX_NAME_LENGTH);
    }
}

void load_elements() {
    FILE *file;
    char line[100];
    int i = 0;
    file = fopen("elements.txt", "r");
    if (file == NULL) {
        printf("Error: Could not open elements.txt\n");
        exit(1);
    }
    while (fgets(line, sizeof(line), file)!= NULL) {
        sscanf(line, "%s %s %d", elements[i].name, elements[i].symbol, &elements[i].atomic_number);
        i++;
    }
    fclose(file);
}

void print_periodic_table() {
    int i, j;
    for (i = 0; i < NUM_ELEMENTS; i++) {
        printf("%-40s %-3s %d\n", elements[i].name, elements[i].symbol, elements[i].atomic_number);
    }
}

int main() {
    srand(time(NULL));
    initialize_elements();
    load_elements();
    print_periodic_table();
    return 0;
}