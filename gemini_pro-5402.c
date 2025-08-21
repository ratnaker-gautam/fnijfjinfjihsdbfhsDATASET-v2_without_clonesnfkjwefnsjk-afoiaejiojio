//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEDICINES 100

typedef struct medicine {
    char name[50];
    int quantity;
    float price;
} medicine;

medicine medicines[MAX_MEDICINES];
int num_medicines = 0;

void add_medicine(char *name, int quantity, float price) {
    if (num_medicines >= MAX_MEDICINES) {
        printf("Error: Maximum number of medicines reached.\n");
        return;
    }

    strcpy(medicines[num_medicines].name, name);
    medicines[num_medicines].quantity = quantity;
    medicines[num_medicines].price = price;

    num_medicines++;
}

void print_medicines() {
    for (int i = 0; i < num_medicines; i++) {
        printf("%s %d %f\n", medicines[i].name, medicines[i].quantity, medicines[i].price);
    }
}

void search_medicine(char *name) {
    for (int i = 0; i < num_medicines; i++) {
        if (strcmp(medicines[i].name, name) == 0) {
            printf("Medicine found: %s %d %f\n", medicines[i].name, medicines[i].quantity, medicines[i].price);
            return;
        }
    }

    printf("Medicine not found.\n");
}

void remove_medicine(char *name) {
    for (int i = 0; i < num_medicines; i++) {
        if (strcmp(medicines[i].name, name) == 0) {
            for (int j = i + 1; j < num_medicines; j++) {
                medicines[j - 1] = medicines[j];
            }

            num_medicines--;
            return;
        }
    }

    printf("Medicine not found.\n");
}

int main() {
    add_medicine("Paracetamol", 100, 10.0);
    add_medicine("Ibuprofen", 50, 15.0);
    add_medicine("Aspirin", 25, 5.0);

    print_medicines();

    search_medicine("Paracetamol");
    search_medicine("Aspirin");
    search_medicine("Tylenol");

    remove_medicine("Ibuprofen");
    print_medicines();

    return 0;
}