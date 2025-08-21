//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: unmistakable
#include<stdio.h>
#include<stdlib.h>
#include<ctype.h>
#include<string.h>

#define MAX_ELEMENTS 118

typedef struct {
    char name[3];
    char symbol[3];
    int atomic_number;
    int group;
    int period;
} element;

element elements[MAX_ELEMENTS];

void init_elements() {
    int i = 0;
    strcpy(elements[i].name, "H");
    strcpy(elements[i].symbol, "H");
    elements[i].atomic_number = 1;
    elements[i].group = 1;
    elements[i].period = 1;
    i++;

    strcpy(elements[i].name, "He");
    strcpy(elements[i].symbol, "He");
    elements[i].atomic_number = 2;
    elements[i].group = 18;
    elements[i].period = 1;
    i++;

    // Add more elements here
}

void print_elements() {
    int i = 0;
    while (i < MAX_ELEMENTS) {
        printf("%-10s %-10s %d %d %d\n", elements[i].name, elements[i].symbol, elements[i].atomic_number, elements[i].group, elements[i].period);
        i++;
    }
}

int main() {
    init_elements();
    print_elements();

    return 0;
}