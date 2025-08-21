//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[100];
    int quantity;
    float price;
} medicine;

int main() {
    int n, i, choice;
    medicine *meds;

    printf("Welcome to the World's Funniest Medical Store!\n");
    printf("How many medicines would you like to add? ");
    scanf("%d", &n);

    meds = (medicine *)malloc(n * sizeof(medicine));

    for (i = 0; i < n; i++) {
        printf("Medicine %d:\n", i + 1);
        printf("Name: ");
        scanf(" %[^\n]%*c", meds[i].name);
        printf("Quantity: ");
        scanf("%d", &meds[i].quantity);
        printf("Price: ");
        scanf("%f", &meds[i].price);
    }

    while (1) {
        printf("\n1. List all medicines\n");
        printf("2. Search for a medicine\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nHere is the list of all medicines:\n");
                for (i = 0; i < n; i++) {
                    printf("%d. %s - Quantity: %d, Price: %.2f\n", i + 1, meds[i].name, meds[i].quantity, meds[i].price);
                }
                break;
            case 2:
                char search[100];
                printf("\nEnter the name of the medicine you want to search for: ");
                scanf(" %[^\n]%*c", search);
                for (i = 0; i < n; i++) {
                    if (strcmp(meds[i].name, search) == 0) {
                        printf("\nMedicine found!\n");
                        printf("Name: %s\n", meds[i].name);
                        printf("Quantity: %d\n", meds[i].quantity);
                        printf("Price: %.2f\n", meds[i].price);
                        break;
                    }
                }
                if (i == n) {
                    printf("\nMedicine not found!\n");
                }
                break;
            case 3:
                printf("\nThank you for shopping at the World's Funniest Medical Store! Come again soon!\n");
                return 0;
            default:
                printf("\nInvalid choice!\n");
                break;
        }
    }

    return 0;
}