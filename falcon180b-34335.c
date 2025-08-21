//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 118 //number of elements in the periodic table

struct element {
    char symbol[3];
    char name[20];
    int atomic_number;
    float atomic_weight;
    char category[20];
};

void init_periodic_table(struct element table[]) {
    int i;
    for (i = 0; i < SIZE; i++) {
        table[i].symbol[0] = '\0';
        table[i].name[0] = '\0';
        table[i].atomic_number = 0;
        table[i].atomic_weight = 0;
        table[i].category[0] = '\0';
    }
}

void generate_periodic_table(struct element table[]) {
    int i;
    srand(time(0)); //initialize random seed
    for (i = 0; i < SIZE; i++) {
        table[i].symbol[0] = 'A' + rand() % 26; //generate random symbol
        table[i].name[0] = 'A' + rand() % 26; //generate random name
        table[i].atomic_number = rand() % 100; //generate random atomic number
        table[i].atomic_weight = rand() % 100; //generate random atomic weight
        strcpy(table[i].category, "Random Category"); //assign a random category
    }
}

void display_periodic_table(struct element table[]) {
    int i;
    for (i = 0; i < SIZE; i++) {
        printf("%-5s %-20s %d %10.2f %-20s\n", table[i].symbol, table[i].name, table[i].atomic_number, table[i].atomic_weight, table[i].category);
    }
}

int main() {
    struct element periodic_table[SIZE];
    init_periodic_table(periodic_table);
    generate_periodic_table(periodic_table);
    display_periodic_table(periodic_table);
    return 0;
}