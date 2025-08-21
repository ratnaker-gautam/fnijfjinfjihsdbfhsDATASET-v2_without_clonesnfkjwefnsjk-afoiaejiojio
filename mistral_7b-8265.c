//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define some funny structs and enums
typedef struct {
    char name[50];
    float balance;
    int mood;
} Customer;

enum Mood {
    SAD = -1,
    NEUTRAL = 0,
    HAPPY = 1
};

// Create a global array to store our customers
Customer bank[100];

// Define some funny functions
void deposit(Customer* customer, float amount) {
    customer->balance += amount;
    customer->mood = HAPPY;
    printf("%s deposited %0.2f and is now feeling %s.\n", customer->name, amount, (customer->mood == HAPPY) ? "happy as a clam" : "as sad as a wet cat");
}

void withdraw(Customer* customer, float amount) {
    if (customer->balance >= amount) {
        customer->balance -= amount;
        customer->mood = NEUTRAL;
        printf("%s withdrew %0.2f and is now feeling %s.\n", customer->name, amount, (customer->mood == NEUTRAL) ? "meh" : "terrible");
    } else {
        printf("%s tried to withdraw %0.2f but failed.\n", customer->name, amount);
    }
}

// Initialize a new customer with a funny name and a sad mood
void create_customer(int index, const char* name) {
    strcpy(bank[index].name, name);
    bank[index].balance = 0.0;
    bank[index].mood = SAD;
    printf("%s has joined the bank and is feeling %s.\n", name, (bank[index].mood == SAD) ? "sadder than a box of kittens" : "excited as a puppy");
}

int main() {
    // Initialize some customers
    create_customer(0, "Mr. Bean");
    create_customer(1, "Minnie Mouse");
    create_customer(2, "The Rock");

    // Perform some funny transactions
    deposit(&bank[0], 100.0);
    withdraw(&bank[1], 50.0);
    deposit(&bank[2], 200.0);
    withdraw(&bank[0], 50.0);

    return 0;
}