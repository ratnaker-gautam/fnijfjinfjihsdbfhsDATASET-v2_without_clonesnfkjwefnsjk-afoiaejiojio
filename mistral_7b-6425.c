//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_MEDICINE 100
#define MAX_NAME_LEN 50
#define MAX_QTY 10

typedef struct {
    char name[MAX_NAME_LEN];
    int qty;
} Medicine;

Medicine stock[MAX_MEDICINE];

void encrypt(char *str, int key) {
    int i;
    for (i = 0; str[i]; i++) {
        if (isalpha(str[i])) {
            str[i] = (char)(((int)str[i] + key - 97) % 26 + 'a');
        }
    }
}

void decrypt(char *str, int key) {
    int i;
    for (i = 0; str[i]; i++) {
        if (isalpha(str[i])) {
            str[i] = (char)(((int)str[i] - key + 26) % 26 + 'a');
        }
    }
}

void add_medicine() {
    int i;
    char name[MAX_NAME_LEN];
    int qty;

    printf("Enter Medicine Name: ");
    scanf("%s", name);
    encrypt(name, 5); // Encrypt name for security

    printf("Enter Quantity: ");
    scanf("%d", &qty);

    for (i = 0; i < MAX_MEDICINE; i++) {
        if (stock[i].qty == 0) {
            strcpy(stock[i].name, name);
            stock[i].qty = qty;
            break;
        }
    }

    if (i == MAX_MEDICINE) {
        printf("Stock Full!\n");
    }
}

void view_inventory() {
    int i;

    printf("\nCurrent Inventory:\n");
    for (i = 0; i < MAX_MEDICINE; i++) {
        if (stock[i].qty > 0) {
            decrypt(stock[i].name, 5); // Decrypt name for readability
            printf("%s: %d\n", stock[i].name, stock[i].qty);
        }
    }
}

int main() {
    int choice;

    for (int i = 0; i < MAX_MEDICINE; i++) {
        stock[i].qty = 0;
    }

    while (1) {
        printf("\n1. Add Medicine\n2. View Inventory\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                add_medicine();
                break;
            case 2:
                view_inventory();
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid Option!\n");
        }
    }

    return 0;
}