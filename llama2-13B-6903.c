//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 100
#define MIN_VALUE -100
#define MAX_VALUE 100

// Define a struct to hold our curious data
struct Curiosity {
    int id;
    char name[20];
    int price;
    int weight;
    int quantity;
};

// Function to generate a random curiosity name
void generate_name(struct Curiosity *curiosity) {
    int i, j;
    for (i = 0; i < 20; i++) {
        // Generate a random letter
        char letter = 'a' + (rand() % 26);
        // Check if the letter is already in the name
        for (j = 0; j < i; j++) {
            if (curiosity->name[j] == letter) {
                // If it is, pick a new letter
                letter = 'a' + (rand() % 26);
            }
        }
        // Add the letter to the name
        curiosity->name[i] = letter;
    }
}

// Function to calculate the weight of a curiosity
int calculate_weight(struct Curiosity *curiosity) {
    int weight = 0;
    for (int i = 0; i < curiosity->quantity; i++) {
        weight += (curiosity->weight * (i + 1));
    }
    return weight;
}

// Function to calculate the total value of a curiosity
int calculate_value(struct Curiosity *curiosity) {
    int value = 0;
    for (int i = 0; i < curiosity->quantity; i++) {
        value += (curiosity->price * (i + 1));
    }
    return value;
}

// Function to print the curiosity details
void print_curiosity(struct Curiosity *curiosity) {
    printf("Curiosity #%d: %s\n", curiosity->id, curiosity->name);
    printf("Price: %d\n", curiosity->price);
    printf("Weight: %d\n", calculate_weight(curiosity));
    printf("Value: %d\n", calculate_value(curiosity));
}

int main() {
    // Create an array of curiosities
    struct Curiosity curiosities[5];
    for (int i = 0; i < 5; i++) {
        // Generate a random name and price for the curiosity
        generate_name(&curiosities[i]);
        curiosities[i].price = (rand() % 100) + 1;
        curiosities[i].weight = (rand() % 100) + 1;
        curiosities[i].quantity = (rand() % 10) + 1;
    }

    // Print the curiosity details
    for (int i = 0; i < 5; i++) {
        print_curiosity(&curiosities[i]);
    }

    return 0;
}