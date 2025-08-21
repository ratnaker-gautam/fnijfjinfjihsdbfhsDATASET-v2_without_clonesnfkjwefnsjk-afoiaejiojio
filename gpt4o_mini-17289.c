//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SHAPESHIFTERS 10
#define MAX_PROBABILITIES 5

typedef struct {
    char name[30];
    int shapeType; // 0: humanoid, 1: animal, 2: vehicle
    float probability; // Probability of invasion associated with this shape
} ShapeShifter;

void initializeShapeShifter(ShapeShifter *s, char *name, int shapeType, float probability) {
    strcpy(s->name, name);
    s->shapeType = shapeType;
    s->probability = probability;
}

void printShapeShifter(ShapeShifter *s) {
    const char* shapeNames[] = {"Humanoid", "Animal", "Vehicle"};
    printf("Name: %s, Shape: %s, Invasion Probability: %.2f%%\n",
           s->name, shapeNames[s->shapeType], s->probability);
}

float calculateOverallProbability(ShapeShifter *shapeshifters, int count) {
    float totalProbability = 0.0;
    for (int i = 0; i < count; i++) {
        totalProbability += shapeshifters[i].probability;
    }
    return totalProbability / count;
}

void randomizeProbabilities(ShapeShifter *shapeshifters, int count) {
    srand(time(NULL));
    for (int i = 0; i < count; i++) {
        shapeshifters[i].probability = (rand() % 1000) / 10.0; // Gives a value from 0.0 to 99.9
    }
}

void menu() {
    printf("\n--- Alien Invasion Probability Calculator ---\n");
    printf("1. View Shape Shifters\n");
    printf("2. Update Probabilities\n");
    printf("3. Calculate Overall Probability\n");
    printf("4. Exit\n");
}

int main() {
    ShapeShifter shapeshifters[MAX_SHAPESHIFTERS];
    int count = 0, choice;

    // Initializing some Shape Shifters
    initializeShapeShifter(&shapeshifters[count++], "Zorg", 0, 0);
    initializeShapeShifter(&shapeshifters[count++], "Fluffy", 1, 0);
    initializeShapeShifter(&shapeshifters[count++], "X-Tra", 2, 0);
    initializeShapeShifter(&shapeshifters[count++], "Grok", 0, 0);
    initializeShapeShifter(&shapeshifters[count++], "Blorp", 1, 0);

    while (1) {
        menu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: 
                printf("\n--- Shape Shifters ---\n");
                for (int i = 0; i < count; i++) {
                    printShapeShifter(&shapeshifters[i]);
                }
                break;
            case 2: 
                randomizeProbabilities(shapeshifters, count);
                printf("Probabilities have been updated randomly.\n");
                break;
            case 3: 
                {
                    float overallProbability = calculateOverallProbability(shapeshifters, count);
                    printf("Overall Alien Invasion Probability: %.2f%%\n", overallProbability);
                }
                break;
            case 4: 
                printf("Exiting program.\n");
                return 0;
            default: 
                printf("Invalid choice. Please choose again.\n");
                break;
        }
    }

    return 0;
}