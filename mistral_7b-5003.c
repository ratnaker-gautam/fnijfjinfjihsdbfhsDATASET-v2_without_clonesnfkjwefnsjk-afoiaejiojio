//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEDICINE 10
#define MAX_NAME_LENGTH 20

struct Medicine {
    char name[MAX_NAME_LENGTH];
    int stock;
};

struct Medicine medicine[MAX_MEDICINE];

void initializeMedicines() {
    for (int i = 0; i < MAX_MEDICINE; i++) {
        strcpy(medicine[i].name, "Unknown");
        medicine[i].stock = 0;
    }
}

void addMedicine(char *name, int quantity) {
    for (int i = 0; i < MAX_MEDICINE; i++) {
        if (strcmp(medicine[i].name, name) == 0) {
            medicine[i].stock += quantity;
            return;
        }
    }

    strcpy(medicine[MAX_MEDICINE - 1].name, name);
    medicine[MAX_MEDICINE - 1].stock = quantity;
}

void displayInventory() {
    printf("\nCurrent Inventory:\n");

    for (int i = 0; i < MAX_MEDICINE; i++) {
        printf("%s: %d\n", medicine[i].name, medicine[i].stock);
    }
}

int main() {
    initializeMedicines();

    char command[20];
    char name[MAX_NAME_LENGTH];
    int quantity;

    while (1) {
        printf("\nWelcome to the Post-Apocalyptic Medical Supply Store\n");
        printf("Please enter a command (ADD <name> <quantity> | DISPLAY | EXIT):\n");
        scanf("%s", command);

        if (strcmp(command, "ADD") == 0) {
            scanf("%s %d", name, &quantity);
            addMedicine(name, quantity);
        } else if (strcmp(command, "DISPLAY") == 0) {
            displayInventory();
        } else if (strcmp(command, "EXIT") == 0) {
            break;
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}