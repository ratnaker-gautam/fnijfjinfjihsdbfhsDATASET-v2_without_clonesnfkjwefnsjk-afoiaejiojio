//MISTRAL-7B DATASET v1.0 Category: Linked list operations ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x, y, z;
    int hydrogen_bonds;
    struct water_molecule *next;
} water_molecule;

void initialize_list(water_molecule **head) {
    *head = NULL;
}

void add_water_molecule(water_molecule **head, double x, double y, double z) {
    water_molecule *new_node = (water_molecule *)malloc(sizeof(water_molecule));
    new_node->x = x;
    new_node->y = y;
    new_node->z = z;
    new_node->hydrogen_bonds = 0;
    new_node->next = *head;
    *head = new_node;
}

void calculate_hydrogen_bonds(water_molecule *molecule, water_molecule *list) {
    water_molecule *current = list;
    double distance;

    while (current != NULL) {
        distance = sqrt(pow(molecule->x - current->x, 2) + pow(molecule->y - current->y, 2) + pow(molecule->z - current->z, 2));

        if (distance < 3.8) { // Hydrogen bond threshold
            molecule->hydrogen_bonds++;
            current->hydrogen_bonds++;
        }
        current = current->next;
    }
}

void print_water_molecules(water_molecule *list) {
    water_molecule *current = list;

    while (current != NULL) {
        printf("Water Molecule: (%lf, %lf, %lf) Hydrogen Bonds: %d\n", current->x, current->y, current->z, current->hydrogen_bonds);
        current = current->next;
    }
}

int main() {
    water_molecule *head = NULL;

    initialize_list(&head);

    add_water_molecule(&head, 0.0, 0.0, 0.0);
    add_water_molecule(&head, 1.0, 1.0, 1.0);
    add_water_molecule(&head, 2.0, 2.0, 2.0);

    printf("Before Hydrogen Bond Calculation:\n");
    print_water_molecules(head);

    calculate_hydrogen_bonds(head->next, head);

    printf("\nAfter Hydrogen Bond Calculation:\n");
    print_water_molecules(head);

    return 0;
}