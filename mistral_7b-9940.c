//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEDICINE 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int stock;
    int reorder_level;
} Medicine;

void initializeMedicine(Medicine *medicine, char *name, int stock, int reorder_level) {
    strcpy(medicine->name, name);
    medicine->stock = stock;
    medicine->reorder_level = reorder_level;
}

void addMedicine(Medicine medicines[] , char *name, int stock, int reorder_level) {
    for(int i = 0; i < MAX_MEDICINE; i++) {
        if(medicines[i].stock == 0) {
            initializeMedicine(&medicines[i], name, stock, reorder_level);
            break;
        }
    }
}

void displayMedicines(Medicine medicines[]) {
    printf("{");
    for(int i = 0; i < MAX_MEDICINE; i++) {
        if(medicines[i].stock > 0) {
            printf("{\"name\":\"%s\",\"stock\":%d}", medicines[i].name, medicines[i].stock);
            if(i != MAX_MEDICINE-1) {
                printf(",");
            }
        }
    }
    printf("}");
}

int main() {
    Medicine medicines[MAX_MEDICINE];

    addMedicine(medicines, "Paracetamol", 20, 10);
    addMedicine(medicines, "Ibuprofen", 15, 5);
    addMedicine(medicines, "Aspirin", 12, 3);

    printf("Available Medicines:\n");
    displayMedicines(medicines);

    return 0;
}