//GPT-4o-mini DATASET v1.0 Category: Cafe Billing System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
} Item;

typedef struct {
    Item menu[MAX_ITEMS];
    int itemCount;
} Cafe;

Cafe initializeCafe();
void displayMenu(Cafe cafe);
void takeOrder(Cafe cafe);
void calculateBill(Cafe cafe, int order[], int count);

int main() {
    Cafe myCafe = initializeCafe();
    takeOrder(myCafe);
    return 0;
}

Cafe initializeCafe() {
    Cafe cafe;
    cafe.itemCount = 5;
    
    strcpy(cafe.menu[0].name, "Juliet's Latte");
    cafe.menu[0].price = 3.50;
    
    strcpy(cafe.menu[1].name, "Romeo's Mocha");
    cafe.menu[1].price = 4.00;
    
    strcpy(cafe.menu[2].name, "Merry Muffin");
    cafe.menu[2].price = 2.50;
    
    strcpy(cafe.menu[3].name, "Daring Danish");
    cafe.menu[3].price = 3.00;
    
    strcpy(cafe.menu[4].name, "Savory Scone");
    cafe.menu[4].price = 2.75;
    
    return cafe;
}

void displayMenu(Cafe cafe) {
    printf("Welcome to Verona Cafe, where love brews in every cup!\n");
    printf("Here's our charming menu:\n");
    
    for (int i = 0; i < cafe.itemCount; i++) {
        printf("%d. %s - $%.2f\n", i + 1, cafe.menu[i].name, cafe.menu[i].price);
    }
}

void takeOrder(Cafe cafe) {
    int order[MAX_ITEMS];
    int count = 0;
    int choice;
    
    displayMenu(cafe);
    
    printf("Place thy enchanting order (Enter 0 to finish):\n");
    
    while (1) {
        printf("Choose an item (number): ");
        scanf("%d", &choice);
        
        if (choice == 0) {
            break;
        }
        else if (choice < 1 || choice > cafe.itemCount) {
            printf("Alas! Choose a valid number.\n");
        }
        else {
            order[count++] = choice - 1; // Store the index
            printf("Thou hast chosen: %s\n", cafe.menu[choice - 1].name);
        }
        
        if (count >= MAX_ITEMS) {
            printf("The banquet is full, completing thy order!\n");
            break;
        }
    }
    
    calculateBill(cafe, order, count);
}

void calculateBill(Cafe cafe, int order[], int count) {
    printf("Herein lies thy bill:\n");
    
    float total = 0.0;

    for (int i = 0; i < count; i++) {
        printf("%s - $%.2f\n", cafe.menu[order[i]].name, cafe.menu[order[i]].price);
        total += cafe.menu[order[i]].price;
    }
    
    printf("Total: $%.2f\n", total);
    
    if (total > 20.0) {
        printf("Thou art bestowed with a discount of 5 dollars!\n");
        total -= 5.0;
    }
    
    printf("Final Amount: $%.2f\n", total);
    printf("To love and enjoy the taste of harmony, your order has been served!\n");
}