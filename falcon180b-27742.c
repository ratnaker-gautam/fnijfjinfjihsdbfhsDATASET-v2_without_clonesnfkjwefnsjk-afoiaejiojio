//Falcon-180B DATASET v1.0 Category: Data mining ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// define the number of items to be sold
#define NUM_ITEMS 10

// define the number of customers
#define NUM_CUSTOMERS 100

// define the maximum price of an item
#define MAX_PRICE 100

// define the structure for each customer's purchase history
typedef struct {
    int customer_id;
    int num_items_purchased;
    int total_price;
} purchase_history_t;

// define the structure for each item
typedef struct {
    int item_id;
    int price;
} item_t;

// define the array of purchase histories
purchase_history_t purchase_history[NUM_CUSTOMERS];

// define the array of items
item_t items[NUM_ITEMS];

// define the function to generate random prices for each item
void generate_random_prices() {
    for (int i = 0; i < NUM_ITEMS; i++) {
        items[i].price = rand() % MAX_PRICE;
    }
}

// define the function to generate random purchase histories for each customer
void generate_random_purchase_histories() {
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        purchase_history[i].customer_id = i;
        purchase_history[i].num_items_purchased = rand() % NUM_ITEMS;
        purchase_history[i].total_price = 0;
    }
}

// define the function to print the purchase history for each customer
void print_purchase_history(int customer_id) {
    printf("Customer ID: %d\n", customer_id);
    printf("Number of items purchased: %d\n", purchase_history[customer_id].num_items_purchased);
    printf("Total price: $%d\n", purchase_history[customer_id].total_price);
}

// define the main function
int main() {
    // seed the random number generator with the current time
    srand(time(NULL));

    // generate random prices for each item
    generate_random_prices();

    // generate random purchase histories for each customer
    generate_random_purchase_histories();

    // print the purchase history for each customer
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        print_purchase_history(i);
    }

    return 0;
}