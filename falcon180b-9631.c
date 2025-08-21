//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: minimalist
#include <stdio.h>
#include <string.h>

#define MAX_ELEMENTS 118

struct Element {
    char symbol[3];
    char name;
    int atomic_number;
    char category[10];
};

void print_table() {
    printf("+-----------------+-----------------+\n");
    printf("| Symbol          | Name            |\n");
    printf("+-----------------+-----------------+\n");
}

void print_element(struct Element element) {
    printf("| %-3s | %-14s | %d |\n", element.symbol, element.name, element.atomic_number);
}

int main() {
    struct Element elements[MAX_ELEMENTS];
    int i = 0;

    // Initialize elements array
    elements[i].symbol[0] = 'H';
    elements[i].symbol[1] = 'e';
    elements[i].symbol[2] = '\0';
    elements[i].name = 'H';
    elements[i].atomic_number = 1;
    strcpy(elements[i].category, "Nonmetal");
    i++;

    elements[i].symbol[0] = 'H';
    elements[i].symbol[1] = 'e';
    elements[i].symbol[2] = '\0';
    elements[i].name = 'He';
    elements[i].atomic_number = 2;
    strcpy(elements[i].category, "Noble gas");
    i++;

    //...

    print_table();

    for (int j = 0; j < i; j++) {
        print_element(elements[j]);
    }

    return 0;
}