//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CARTS 10
#define MAX_BAGS_PER_CART 8
#define BAG_TYPES 4
#define BAG_TYPE_LARGE 0
#define BAG_TYPE_MEDIUM 1
#define BAG_TYPE_SMALL 2
#define BAG_TYPE_TINY 3

// Bag structure
typedef struct {
    int type;
    int weight;
} Bag;

// Cart structure
typedef struct {
    int numBags;
    Bag bags[MAX_BAGS_PER_CART];
} Cart;

// Function prototypes
void generateBags(Bag bags[], int numBags);
void printBag(Bag bag);
void sortBagsByWeight(Bag bags[], int numBags);
int getCartWeight(Cart cart);
void addBagToCart(Cart* cart, Bag bag);
void printCart(Cart cart);

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    generateBags(bags, NUM_BAGS);

    Cart carts[NUM_CARTS];
    for (int i = 0; i < NUM_CARTS; i++) {
        carts[i].numBags = 0;
    }

    int totalWeight = 0;

    // Add bags to carts
    for (int i = 0; i < NUM_BAGS; i++) {
        int cartIndex = rand() % NUM_CARTS;
        addBagToCart(&carts[cartIndex], bags[i]);
        totalWeight += bags[i].weight;
    }

    // Print cart weights
    printf("Cart weights:\n");
    for (int i = 0; i < NUM_CARTS; i++) {
        printf("Cart %d: %d kg\n", i+1, getCartWeight(carts[i]));
    }

    printf("\nTotal weight: %d kg\n", totalWeight);

    return 0;
}

void generateBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        bags[i].type = rand() % BAG_TYPES;
        bags[i].weight = rand() % 50 + 1;
    }
}

void printBag(Bag bag) {
    printf("Type: %d, Weight: %d kg\n", bag.type, bag.weight);
}

void sortBagsByWeight(Bag bags[], int numBags) {
    for (int i = 0; i < numBags-1; i++) {
        for (int j = i+1; j < numBags; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int getCartWeight(Cart cart) {
    int weight = 0;
    for (int i = 0; i < cart.numBags; i++) {
        weight += cart.bags[i].weight;
    }
    return weight;
}

void addBagToCart(Cart* cart, Bag bag) {
    if (cart->numBags < MAX_BAGS_PER_CART) {
        cart->bags[cart->numBags] = bag;
        cart->numBags++;
    }
}

void printCart(Cart cart) {
    printf("Cart weight: %d kg\n", getCartWeight(cart));
    printf("Bags:\n");
    for (int i = 0; i < cart.numBags; i++) {
        printBag(cart.bags[i]);
    }
}