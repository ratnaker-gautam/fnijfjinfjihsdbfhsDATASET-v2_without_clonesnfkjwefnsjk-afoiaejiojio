//MISTRAL-7B DATASET v1.0 Category: Periodic Table Quiz ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char symbol[3];
    int atomic_number;
    char name[30];
    char group;
    char period;
} Element;

void print_table_header() {
    printf(" %-2s | %-10s | %-15s | %-5s | %-5s |\n", "No.", "Symbol", "Name", "Group", "Period");
    printf("--------------------------------------------------------------------------------------\n");
}

void print_element(Element e) {
    printf(" %-2d | %-10s | %-15s | %-5c | %-5c |\n", e.atomic_number, e.symbol, e.name, e.group, e.period);
}

void read_elements_from_file(char *filename, Element elements[], int max_elements) {
    FILE *file = fopen(filename, "r");
    int n = 0;

    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", filename);
        exit(1);
    }

    while (n < max_elements && fscanf(file, "%2s %d %30s %s %s\n", elements[n].symbol, &elements[n].atomic_number, elements[n].name, &elements[n].group, &elements[n].period) != EOF) {
        n++;
    }

    fclose(file);
}

int main() {
    Element elements[118]; // Max number of elements in the periodic table
    char filename[] = "elements.txt";

    read_elements_from_file(filename, elements, sizeof(elements) / sizeof(elements[0]));

    print_table_header();

    for (int i = 0; i < sizeof(elements) / sizeof(elements[0]); i++) {
        print_element(elements[i]);
    }

    return 0;
}