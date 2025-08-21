//Falcon-180B DATASET v1.0 Category: Periodic Table Quiz ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* Define the elements of the periodic table */
#define ELEMENTS 118

struct element {
    char name[50];
    int atomic_number;
    float atomic_weight;
};

/* Function to generate a random element */
struct element generate_element() {
    struct element element;
    int i;

    /* Set default values */
    element.atomic_number = 0;
    element.atomic_weight = 0.0;

    /* Choose a random element */
    srand(time(NULL));
    i = rand() % ELEMENTS;

    /* Set the element's properties */
    switch (i) {
        case 0:
            strcpy(element.name, "Hydrogen");
            element.atomic_number = 1;
            element.atomic_weight = 1.008;
            break;
        case 1:
            strcpy(element.name, "Helium");
            element.atomic_number = 2;
            element.atomic_weight = 4.003;
            break;
        case 2:
            strcpy(element.name, "Lithium");
            element.atomic_number = 3;
            element.atomic_weight = 6.941;
            break;
        /*... */
        case 116:
            strcpy(element.name, "Livermorium");
            element.atomic_number = 116;
            element.atomic_weight = 292.0;
            break;
        case 117:
            strcpy(element.name, "Tennessine");
            element.atomic_number = 117;
            element.atomic_weight = 294.0;
            break;
        case 118:
            strcpy(element.name, "Oganesson");
            element.atomic_number = 118;
            element.atomic_weight = 294.0;
            break;
    }

    return element;
}

/* Function to display an element */
void display_element(struct element element) {
    printf("Name: %s\n", element.name);
    printf("Atomic number: %d\n", element.atomic_number);
    printf("Atomic weight: %f\n", element.atomic_weight);
}

/* Main function */
int main() {
    int i;
    struct element element;

    /* Loop through the periodic table */
    for (i = 0; i < ELEMENTS; i++) {
        /* Generate a random element */
        element = generate_element();

        /* Display the element */
        display_element(element);
        printf("\n");
    }

    return 0;
}