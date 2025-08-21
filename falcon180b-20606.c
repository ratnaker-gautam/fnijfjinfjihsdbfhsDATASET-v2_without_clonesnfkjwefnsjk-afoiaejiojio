//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ELEMENTS 118

struct element {
    char symbol[3];
    char name[20];
    int atomic_number;
    char category[10];
};

void generate_table(struct element elements[]) {
    int i, j;

    for (i = 0; i < MAX_ELEMENTS; i++) {
        elements[i].symbol[0] = '\0';
        elements[i].name[0] = '\0';
        elements[i].atomic_number = 0;
        elements[i].category[0] = '\0';
    }

    for (i = 0; i < 18; i++) {
        for (j = 0; j < 8; j++) {
            int index = i * 8 + j;

            if (index < MAX_ELEMENTS) {
                sprintf(elements[index].symbol, "%c%d", 'A' + i, j + 1);
                sprintf(elements[index].name, "Element %d", index + 1);
                elements[index].atomic_number = index + 1;
                strcpy(elements[index].category, "Unknown");
            }
        }
    }

    elements[0].symbol[0] = 'H';
    elements[0].name[0] = '\0';
    elements[0].atomic_number = 1;
    strcpy(elements[0].category, "Nonmetal");

    elements[1].symbol[0] = 'H';
    elements[1].name[0] = '\0';
    elements[1].atomic_number = 1;
    strcpy(elements[1].category, "Noble Gas");

    elements[2].symbol[0] = 'He';
    elements[2].name[0] = '\0';
    elements[2].atomic_number = 2;
    strcpy(elements[2].category, "Noble Gas");

    //... Add more elements here...
}

void print_table(struct element elements[]) {
    int i, j;

    printf("+---+----------------+-----+--------+\n");
    printf("| # | Element         | Sym | Category|\n");
    printf("+===+================+=====+=========+\n");

    for (i = 0; i < MAX_ELEMENTS; i++) {
        if (elements[i].symbol[0]!= '\0') {
            printf("| %2d | %s           | %s | %s    |\n",
                   elements[i].atomic_number,
                   elements[i].name,
                   elements[i].symbol,
                   elements[i].category);
        }
    }

    printf("+---+----------------+-----+--------+\n");
}

int main() {
    struct element elements[MAX_ELEMENTS];

    generate_table(elements);
    print_table(elements);

    return 0;
}