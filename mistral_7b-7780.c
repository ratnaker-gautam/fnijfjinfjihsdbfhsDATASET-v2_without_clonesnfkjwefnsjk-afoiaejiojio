//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef struct Medicine {
    char name[32];
    int stock;
    float price;
} Medicine;

typedef struct Shelf {
    Medicine med[10];
    int capacity;
    int num_meds;
} Shelf;

void initialize_shelf(Shelf* shelf, int capacity) {
    shelf->capacity = capacity;
    shelf->num_meds = 0;
}

bool add_medicine(Shelf* shelf, const char* name, int stock, float price) {
    if (shelf->num_meds >= shelf->capacity) return false;

    strcpy(shelf->med[shelf->num_meds].name, name);
    shelf->med[shelf->num_meds].stock = stock;
    shelf->med[shelf->num_meds].price = price;
    shelf->num_meds++;

    printf("Added %s to shelf.\n", name);
    return true;
}

void display_shelf(const Shelf* shelf) {
    printf("Shelf contents:\n");
    for (int i = 0; i < shelf->num_meds; i++) {
        printf("%s [%d units, $%.2f/unit]\n", shelf->med[i].name, shelf->med[i].stock, shelf->med[i].price);
    }
}

int main() {
    Shelf pharmacy;
    initialize_shelf(&pharmacy, 5);

    add_medicine(&pharmacy, "Aspirin", 50, 0.50);
    add_medicine(&pharmacy, "Paracetamol", 25, 0.75);
    add_medicine(&pharmacy, "Ibuprofen", 30, 1.00);
    add_medicine(&pharmacy, "Acetaminophen", 40, 1.20);
    add_medicine(&pharmacy, "Dexamethasone", 15, 2.50);

    display_shelf(&pharmacy);

    return 0;
}