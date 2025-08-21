//GPT-4o-mini DATASET v1.0 Category: Greedy Algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    int value;
    int weight;
} Item;

void sortItems(Item items[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if ((float)items[j].value / items[j].weight < (float)items[j + 1].value / items[j + 1].weight) {
                Item temp = items[j];
                items[j] = items[j + 1];
                items[j + 1] = temp;
            }
        }
    }
}

float greedyKnapsack(Item items[], int n, int capacity) {
    sortItems(items, n);
    float totalValue = 0.0;
    
    for (int i = 0; i < n; i++) {
        if (capacity <= 0) {
            break;
        }
        
        if (items[i].weight <= capacity) {
            totalValue += items[i].value;
            capacity -= items[i].weight;
            printf("Inserting full item: Value = %d, Weight = %d\n", items[i].value, items[i].weight);
        } else {
            totalValue += (float)items[i].value / items[i].weight * capacity;
            printf("Inserting partial item: Value = %d, Weight = %d (taking %d)\n",
                   items[i].value, items[i].weight, capacity);
            capacity = 0; // Bag is full
        }
    }
    
    return totalValue;
}

// Surreal world where values are represented as whimsical creatures
void createItems(Item items[], int count) {
    for (int i = 0; i < count; i++) {
        items[i].value = rand() % 100 + 1; // Random values from 1 to 100
        items[i].weight = rand() % 50 + 1; // Random weights from 1 to 50
        printf("Creating item %d: A magical creature with Value = %d, Weight = %d\n", 
               i + 1, items[i].value, items[i].weight);
    }
}

int main() {
    srand(42); // Seed for reproducibility
    int count = 10;
    int capacity = 100;
    Item items[MAX_ITEMS];
    
    // Enter a dreamlike realm of object creation
    createItems(items, count);
    
    float maxValue = greedyKnapsack(items, count, capacity);
    printf("\nIn this ethereal capacity, the maximum value of our enchanted knapsack is: %.2f\n", maxValue);
    
    return 0;
}