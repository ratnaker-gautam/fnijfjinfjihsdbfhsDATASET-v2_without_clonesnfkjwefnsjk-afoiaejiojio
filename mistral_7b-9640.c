//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEDICINE_NAME_LENGTH 50
#define MAX_MEDICINES 10
#define MAX_QUANTITY 50

typedef struct Medicine {
    char name[MAX_MEDICINE_NAME_LENGTH];
    int quantity;
} Medicine;

Medicine medicines[MAX_MEDICINES];

void initialize_medicines() {
    int i;
    for (i = 0; i < MAX_MEDICINES; i++) {
        strcpy(medicines[i].name, "");
        medicines[i].quantity = 0;
    }
}

void add_medicine(char *name, int quantity) {
    int i;
    for (i = 0; i < MAX_MEDICINES; i++) {
        if (strlen(medicines[i].name) == 0) {
            strcpy(medicines[i].name, name);
            medicines[i].quantity = quantity;
            break;
        }
    }
}

void display_medicines() {
    int i;
    for (i = 0; i < MAX_MEDICINES; i++) {
        if (strlen(medicines[i].name) != 0) {
            printf("%s: %d\n", medicines[i].name, medicines[i].quantity);
        }
    }
}

int main() {
    char command[10];
    char name[MAX_MEDICINE_NAME_LENGTH];
    int quantity, i;

    initialize_medicines();

    while (1) {
        printf("\nMEDICAL STORE MANAGEMENT SYSTEM\n");
        printf("-------------------------------\n");
        printf("Enter command (ADD/DISP/QUIT): ");
        scanf("%s", command);

        if (strcmp(command, "QUIT") == 0) {
            break;
        }

        if (strcmp(command, "ADD") == 0) {
            printf("Enter medicine name: ");
            scanf("%s", name);
            printf("Enter medicine quantity: ");
            scanf("%d", &quantity);

            add_medicine(name, quantity);
        }

        if (strcmp(command, "DISP") == 0) {
            display_medicines();
        }
    }

    return 0;
}