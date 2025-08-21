//Falcon2-11B DATASET v1.0 Category: Greedy Algorithms ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the structure for a merchant
struct Merchant {
    int id;
    char name[50];
    int inventory[5];
    int prices[5];
    int profit;
};

// Define the structure for a customer
struct Customer {
    int id;
    char name[50];
    int budget;
    int purchase[5];
    int profit;
};

// Function to initialize the merchant
void initMerchant(struct Merchant* merchant) {
    merchant->id = rand() % 1000;
    srand(time(NULL));
    sprintf(merchant->name, "Merchant %d", merchant->id);
    for (int i = 0; i < 5; i++) {
        merchant->inventory[i] = rand() % 100;
        merchant->prices[i] = rand() % 100;
    }
    merchant->profit = 0;
}

// Function to initialize the customer
void initCustomer(struct Customer* customer) {
    customer->id = rand() % 1000;
    srand(time(NULL));
    sprintf(customer->name, "Customer %d", customer->id);
    customer->budget = rand() % 1000;
    for (int i = 0; i < 5; i++) {
        customer->purchase[i] = rand() % 100;
    }
    customer->profit = 0;
}

// Function to determine the optimal price for a good
int optimalPrice(struct Merchant* merchant, struct Customer* customer) {
    int maxPrice = 0;
    int minPrice = 100;
    int maxProfit = 0;
    for (int i = 0; i < 5; i++) {
        if (merchant->inventory[i] == 0) {
            continue;
        }
        int profit = merchant->prices[i] * merchant->inventory[i] - merchant->prices[i] * merchant->inventory[i];
        if (profit > maxProfit) {
            maxProfit = profit;
            maxPrice = merchant->prices[i];
            minPrice = merchant->prices[i];
        } else if (profit < maxProfit) {
            maxProfit = profit;
            minPrice = merchant->prices[i];
        }
    }
    return maxPrice;
}

// Function to simulate the market
void simulateMarket(struct Merchant* merchants, struct Customer* customers, int numMerchants, int numCustomers) {
    int totalProfit = 0;
    for (int i = 0; i < numCustomers; i++) {
        for (int j = 0; j < numMerchants; j++) {
            int price = optimalPrice(merchants + j, customers + i);
            if (price > customers[i].budget) {
                continue;
            }
            int profit = price * customers[i].purchase[j] - price * customers[i].purchase[j];
            customers[i].profit += profit;
            merchants[j].profit += price * customers[i].purchase[j];
            totalProfit += profit;
        }
    }
    printf("Total profit: %d\n", totalProfit);
}

int main() {
    srand(time(NULL));

    struct Merchant merchants[10];
    for (int i = 0; i < 10; i++) {
        initMerchant(&merchants[i]);
    }

    struct Customer customers[10];
    for (int i = 0; i < 10; i++) {
        initCustomer(&customers[i]);
    }

    int numMerchants = 10;
    int numCustomers = 10;

    simulateMarket(merchants, customers, numMerchants, numCustomers);

    return 0;
}