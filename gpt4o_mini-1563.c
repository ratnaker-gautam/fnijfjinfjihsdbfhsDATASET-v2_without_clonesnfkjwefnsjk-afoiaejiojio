//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 256
#define MAX_FRUITS 100

typedef struct {
    char name[50];
    float weight;
    int quantity;
} Fruit;

void parseLine(char *line, Fruit *fruit) {
    char *token = strtok(line, ",");
    if (token != NULL) {
        strcpy(fruit->name, token);
    }

    token = strtok(NULL, ",");
    if (token != NULL) {
        fruit->weight = atof(token);
    }

    token = strtok(NULL, ",");
    if (token != NULL) {
        fruit->quantity = atoi(token);
    }
}

void printFruits(Fruit *fruits, int count) {
    printf("Fruit Data:\n");
    printf("Name                Weight    Quantity\n");
    printf("-----------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%-20s %-10.2f %-10d\n", fruits[i].name, fruits[i].weight, fruits[i].quantity);
    }
}

void calculateTotals(Fruit *fruits, int count, float *totalWeight, int *totalQuantity) {
    *totalWeight = 0.0;
    *totalQuantity = 0;

    for (int i = 0; i < count; i++) {
        *totalWeight += fruits[i].weight * fruits[i].quantity;
        *totalQuantity += fruits[i].quantity;
    }
}

float calculateAverageWeight(float totalWeight, int totalQuantity) {
    if (totalQuantity == 0) {
        return 0;
    }
    return totalWeight / totalQuantity;
}

int main() {
    FILE *file = fopen("fruits.csv", "r");
    if (file == NULL) {
        perror("Unable to open file");
        return 1;
    }

    Fruit fruits[MAX_FRUITS];
    char line[MAX_LINE_LENGTH];
    int count = 0;

    // Read the CSV file line by line
    while (fgets(line, sizeof(line), file) && count < MAX_FRUITS) {
        line[strcspn(line, "\n")] = 0; // Remove newline character
        parseLine(line, &fruits[count]);
        count++;
    }

    fclose(file);

    // Print the fruits data
    printFruits(fruits, count);

    // Calculate totals
    float totalWeight = 0.0;
    int totalQuantity = 0;
    calculateTotals(fruits, count, &totalWeight, &totalQuantity);

    // Calculate average weight per fruit
    float averageWeight = calculateAverageWeight(totalWeight, totalQuantity);

    // Print statistics
    printf("\nStatistics:\n");
    printf("Total Weight:        %.2f\n", totalWeight);
    printf("Total Quantity:      %d\n", totalQuantity);
    printf("Average Weight:      %.2f\n", averageWeight);

    return 0;
}