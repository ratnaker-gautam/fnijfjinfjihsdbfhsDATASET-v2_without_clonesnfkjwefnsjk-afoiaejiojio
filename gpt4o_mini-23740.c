//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FRUITS 10
#define MAX_NAME_LENGTH 20
#define SALES_DATA_SIZE 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int sales;
} Fruit;

void generateSalesData(Fruit fruits[], int *numFruits) {
    // Creating a joyful list of fictional fruits
    char *fruitNames[] = {"Apple", "Banana", "Orange", "Grape", "Mango", 
                          "Pineapple", "Peach", "Strawberry", "Blueberry", "Kiwi"};
    
    *numFruits = 0;

    for(int i = 0; i < MAX_FRUITS; i++) {
        strcpy(fruits[i].name, fruitNames[i]);
        fruits[i].sales = rand() % 100 + 1; // Random sales from 1 to 100
        (*numFruits)++;
    }
}

void printSalesData(Fruit fruits[], int numFruits) {
    printf("\nFruit Sales Data:\n");
    printf("---------------------------\n");
    for(int i = 0; i < numFruits; i++) {
        printf("%s: %d sales\n", fruits[i].name, fruits[i].sales);
    }
}

void findMostPopularFruit(Fruit fruits[], int numFruits) {
    Fruit mostPopular = fruits[0];
    
    for(int i = 1; i < numFruits; i++) {
        if(fruits[i].sales > mostPopular.sales) {
            mostPopular = fruits[i];
        }
    }
    
    printf("\nMost Popular Fruit: %s with %d sales! 🎉\n", mostPopular.name, mostPopular.sales);
}

int main() {
    printf("🍏 Welcome to the Happy Fruit Sales Data Mining Program! 🍌\n");

    srand(time(NULL)); // Seed the random number generator

    Fruit fruits[MAX_FRUITS];
    int numFruits = 0;
    
    generateSalesData(fruits, &numFruits);
    printSalesData(fruits, numFruits);
    findMostPopularFruit(fruits, numFruits);

    printf("\nThank you for using the Happy Fruit Sales Data Mining Program! 🍉\n");
    
    return 0;
}