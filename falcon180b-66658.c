//Falcon-180B DATASET v1.0 Category: Cafe Billing System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float price;
} Item;

void generateRandomItem(Item* item) {
    srand(time(0));
    int randIndex = rand() % 26;
    switch(randIndex) {
        case 0:
            strcpy(item->name, "Surreal Coffee");
            item->price = 2.99;
            break;
        case 1:
            strcpy(item->name, "Dreamy Latte");
            item->price = 3.49;
            break;
        case 2:
            strcpy(item->name, "Fantasy Frappuccino");
            item->price = 4.99;
            break;
        // Add more items here
    }
}

void printMenu(Item items[]) {
    printf("Welcome to the Surreal Cafe!\n");
    printf("Our menu:\n");
    for(int i=0; i<MAX_ITEMS; i++) {
        if(items[i].name[0]!= '\0') {
            printf("%d. %s - $%.2f\n", i+1, items[i].name, items[i].price);
        }
    }
}

int main() {
    Item menuItems[MAX_ITEMS];

    // Populate menu with random items
    for(int i=0; i<MAX_ITEMS; i++) {
        generateRandomItem(&menuItems[i]);
    }

    int choice;
    float total = 0;

    while(1) {
        system("clear");
        printMenu(menuItems);

        printf("\nEnter your choice: ");
        scanf("%d", &choice);

        if(choice == 0) {
            break;
        } else if(choice > 0 && choice <= MAX_ITEMS) {
            total += menuItems[choice-1].price;
            printf("\nYou ordered a %s for $%.2f.\n", menuItems[choice-1].name, menuItems[choice-1].price);
        } else {
            printf("\nInvalid choice.\n");
        }
    }

    printf("\nTotal amount due: $%.2f\n", total);

    return 0;
}