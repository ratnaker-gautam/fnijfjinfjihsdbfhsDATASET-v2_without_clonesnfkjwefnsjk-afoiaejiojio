//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ELEMENTS 118
#define ELEMENT_NAME_LENGTH 50
#define ELEMENT_SYMBOL_LENGTH 3

typedef struct {
    char name[ELEMENT_NAME_LENGTH];
    char symbol[ELEMENT_SYMBOL_LENGTH];
    int atomic_number;
    int group;
    int period;
} Element;

Element elements[MAX_ELEMENTS];

void init_elements() {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].atomic_number = 0;
        elements[i].group = 0;
        elements[i].period = 0;
    }
}

void read_elements_from_file(char *filename) {
    FILE *file;
    char line[100];
    int i;

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file %s\n", filename);
        exit(1);
    }

    i = 0;
    while (fgets(line, 100, file)!= NULL) {
        if (i >= MAX_ELEMENTS) {
            printf("Error: too many elements in file %s\n", filename);
            exit(1);
        }

        sscanf(line, "%s %s %d %d %d", elements[i].name, elements[i].symbol, &elements[i].atomic_number, &elements[i].group, &elements[i].period);
        i++;
    }

    fclose(file);
}

void print_elements_table() {
    int i;
    printf("+----+----------------+--------+--------+\n");
    printf("| #  | Name            | Symbol | Atomic # |\n");
    printf("+----+----------------+--------+--------+\n");

    for (i = 0; i < MAX_ELEMENTS; i++) {
        if (elements[i].atomic_number == 0) {
            break;
        }

        printf("| %2d | %-20s | %-3s | %5d |\n", i+1, elements[i].name, elements[i].symbol, elements[i].atomic_number);
    }

    printf("+----+----------------+--------+--------+\n");
}

int main() {
    init_elements();
    read_elements_from_file("elements.txt");
    print_elements_table();

    return 0;
}