//MISTRAL-7B DATASET v1.0 Category: Database simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define NUM_DRINKS 5
#define MIN_COIN 5
#define MAX_COIN 50

typedef struct {
    char name[10];
    int price;
} Drink;

Drink drinks[NUM_DRINKS] = {{"Cola", 25}, {"Pepsi", 30}, {"Soda", 35}, {"Water", 15}, {"Juice", 40}};

int main() {
    int coin, change, selectedDrink, i;
    char drinkName[10];

    printf("Welcome to the Vending Machine!\n");
    printf("Please select a drink number (1-%d): ", NUM_DRINKS);
    scanf("%d", &selectedDrink);

    if (selectedDrink < 1 || selectedDrink > NUM_DRINKS) {
        printf("Invalid selection! Please try again.\n");
        return 1;
    }

    printf("You selected %s which costs %d cents.\n", drinks[selectedDrink - 1].name, drinks[selectedDrink - 1].price);

    printf("Please insert coins: (Min: %d cents, Max: %d cents)\n", MIN_COIN, MAX_COIN);
    while (1) {
        scanf("%d", &coin);
        if (coin < MIN_COIN || coin > MAX_COIN) {
            printf("Invalid coin! Please insert a valid coin.\n");
            continue;
        }

        change = drinks[selectedDrink - 1].price - coin;
        if (change > 0) {
            printf("You need to insert %d more cents to buy %s.\n", change, drinks[selectedDrink - 1].name);
            printf("Please insert coins: (Min: %d cents, Max: %d cents)\n", MIN_COIN, MAX_COIN);
            continue;
        }

        if (change < 0) {
            printf("You have %d cents in change.\n", -change);
            printf("Thank you for using our vending machine! Your %s is on the way.\n", drinks[selectedDrink - 1].name);
            break;
        }

        // In case of a successful transaction, you can add the logic to dispense the drink here.

        return 0;
    }
}