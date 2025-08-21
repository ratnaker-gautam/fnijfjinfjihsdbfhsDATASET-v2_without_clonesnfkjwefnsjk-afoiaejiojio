//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEDICINE 50
#define MAX_QUANTITY 10

typedef struct {
    char name[50];
    int stock;
    float price;
} Medicine;

Medicine medicines[MAX_MEDICINE];

void addMedicine() {
    int i, pos;

    printf("\nEnter Medicine Name: ");
    scanf("%s", medicines[i].name);

    for(i = 0; i < MAX_MEDICINE; i++) {
        if(strcmp(medicines[i].name, medicines[i].name) == 0) {
            printf("Medicine already exists.\n");
            return;
        }
    }

    printf("\nEnter Stock: ");
    scanf("%d", &medicines[i].stock);

    printf("\nEnter Price: ");
    scanf("%f", &medicines[i].price);
}

int main() {
    int choice, i;

    for(i = 0; i < MAX_MEDICINE; i++) {
        medicines[i].stock = 0;
    }

    do {
        printf("\n1. Add Medicine\n");
        printf("2. Display Medicines\n");
        printf("3. Search Medicine\n");
        printf("4. Update Stock\n");
        printf("5. Exit\n");

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                addMedicine();
                break;
            case 2:
                // Display Medicines code here
                break;
            case 3:
                // Search Medicine code here
                break;
            case 4:
                // Update Stock code here
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid Choice.\n");
        }
    } while(choice != 5);

    return 0;
}