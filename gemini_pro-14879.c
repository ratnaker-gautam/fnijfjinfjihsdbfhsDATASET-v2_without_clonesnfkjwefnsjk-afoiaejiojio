//GEMINI-pro DATASET v1.0 Category: Math exercise ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of customers
#define NUM_CUSTOMERS 100

// Define the maximum number of items per customer
#define MAX_ITEMS_PER_CUSTOMER 10

// Define the maximum price of an item
#define MAX_PRICE_PER_ITEM 100

// Define the tax rate
#define TAX_RATE 0.08

// Define the minimum purchase amount for free shipping
#define FREE_SHIPPING_THRESHOLD 50.0

// Define the shipping cost
#define SHIPPING_COST 5.0

// Generate random customer data
struct Customer {
    int id;
    char name[50];
    double total_purchase;
};

struct Customer customers[NUM_CUSTOMERS];

void generate_customers() {
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        customers[i].id = i + 1;
        sprintf(customers[i].name, "Customer %d", i + 1);
        customers[i].total_purchase = 0.0;
    }
}

// Generate random item data
struct Item {
    int id;
    char name[50];
    double price;
};

struct Item items[MAX_ITEMS_PER_CUSTOMER];

void generate_items() {
    for (int i = 0; i < MAX_ITEMS_PER_CUSTOMER; i++) {
        items[i].id = i + 1;
        sprintf(items[i].name, "Item %d", i + 1);
        items[i].price = (double) rand() / (double) RAND_MAX * MAX_PRICE_PER_ITEM;
    }
}

// Simulate customer purchases
void simulate_purchases() {
    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        // Generate the number of items purchased by the customer
        int num_items = (int) rand() / (int) RAND_MAX * MAX_ITEMS_PER_CUSTOMER;

        // Add the items to the customer's cart
        for (int j = 0; j < num_items; j++) {
            // Generate the item ID
            int item_id = (int) rand() / (int) RAND_MAX * MAX_ITEMS_PER_CUSTOMER;

            // Add the item to the customer's cart
            customers[i].total_purchase += items[item_id].price;
        }
    }
}

// Calculate the total revenue
double calculate_total_revenue() {
    double total_revenue = 0.0;

    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        total_revenue += customers[i].total_purchase;
    }

    return total_revenue;
}

// Calculate the average purchase amount
double calculate_average_purchase() {
    double average_purchase = calculate_total_revenue() / NUM_CUSTOMERS;

    return average_purchase;
}

// Calculate the percentage of customers who received free shipping
double calculate_percentage_free_shipping() {
    int num_free_shipping = 0;

    for (int i = 0; i < NUM_CUSTOMERS; i++) {
        if (customers[i].total_purchase >= FREE_SHIPPING_THRESHOLD) {
            num_free_shipping++;
        }
    }

    double percentage_free_shipping = (double) num_free_shipping / (double) NUM_CUSTOMERS * 100.0;

    return percentage_free_shipping;
}

// Print the results
void print_results() {
    printf("Total Revenue: $%.2f\n", calculate_total_revenue());
    printf("Average Purchase: $%.2f\n", calculate_average_purchase());
    printf("Percentage of Customers Who Received Free Shipping: %.2f%%\n", calculate_percentage_free_shipping());
}

int main() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate the customer and item data
    generate_customers();
    generate_items();

    // Simulate the customer purchases
    simulate_purchases();

    // Print the results
    print_results();

    return 0;
}