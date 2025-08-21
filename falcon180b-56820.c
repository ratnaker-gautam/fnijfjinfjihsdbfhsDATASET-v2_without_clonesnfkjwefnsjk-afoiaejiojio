//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

typedef struct {
    char symbol[3];
    char name;
    int atomic_number;
    int atomic_weight;
    char category[12];
} element;

element periodic_table[MAX_ELEMENTS];

void init_periodic_table() {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        periodic_table[i].symbol[0] = '\0';
        periodic_table[i].name = '\0';
        periodic_table[i].atomic_number = 0;
        periodic_table[i].atomic_weight = 0;
        periodic_table[i].category[0] = '\0';
    }
}

void load_periodic_table_data(char *filename) {
    FILE *fp;
    char line[1024];
    int i = 0;
    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: Could not open file %s\n", filename);
        exit(1);
    }
    while (fgets(line, sizeof(line), fp)!= NULL) {
        sscanf(line, "%s %c %d %d %s", periodic_table[i].symbol, &periodic_table[i].name, &periodic_table[i].atomic_number, &periodic_table[i].atomic_weight, periodic_table[i].category);
        i++;
    }
    fclose(fp);
}

void print_periodic_table() {
    int i;
    for (i = 0; i < MAX_ELEMENTS; i++) {
        if (periodic_table[i].symbol[0]!= '\0') {
            printf("%-4s %-4c %-6d %-6d %s\n", periodic_table[i].symbol, periodic_table[i].name, periodic_table[i].atomic_number, periodic_table[i].atomic_weight, periodic_table[i].category);
        }
    }
}

int main() {
    srand(time(NULL));
    init_periodic_table();
    load_periodic_table_data("periodic_table.txt");
    print_periodic_table();
    return 0;
}