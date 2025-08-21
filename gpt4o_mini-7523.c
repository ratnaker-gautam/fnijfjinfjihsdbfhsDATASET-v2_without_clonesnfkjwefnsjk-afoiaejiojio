//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: Sherlock Holmes
#include <stdio.h>
#include <math.h>

#define MAX_CLUES 10

typedef struct {
    char name[50];
    float locationX;
    float locationY;
} Clue;

typedef struct {
    Clue clues[MAX_CLUES];
    int count;
} Case;

void addClue(Case* c, char* name, float x, float y) {
    if (c->count < MAX_CLUES) {
        snprintf(c->clues[c->count].name, sizeof(c->clues[c->count].name), "%s", name);
        c->clues[c->count].locationX = x;
        c->clues[c->count].locationY = y;
        c->count++;
    } else {
        printf("No more clues can be added to this case.\n");
    }
}

float calculateDistance(float x1, float y1, float x2, float y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

void printCaseDetails(Case c) {
    printf("Sherlock Holmes Case Details\n");
    printf("-----------------------------\n");
    for (int i = 0; i < c.count; i++) {
        printf("Clue %d: %s at (%.2f, %.2f)\n", i + 1, c.clues[i].name, c.clues[i].locationX, c.clues[i].locationY);
    }
}

void findNearestClue(Case c, float currentX, float currentY) {
    if (c.count == 0) {
        printf("There are no clues to assess.\n");
        return;
    }

    float nearestDistance = calculateDistance(currentX, currentY, c.clues[0].locationX, c.clues[0].locationY);
    int nearestIndex = 0;

    for (int i = 1; i < c.count; i++) {
        float distance = calculateDistance(currentX, currentY, c.clues[i].locationX, c.clues[i].locationY);
        if (distance < nearestDistance) {
            nearestDistance = distance;
            nearestIndex = i;
        }
    }

    printf("The nearest clue is '%s', located at (%.2f, %.2f) with a distance of %.2f units.\n",
           c.clues[nearestIndex].name,
           c.clues[nearestIndex].locationX,
           c.clues[nearestIndex].locationY,
           nearestDistance);
}

int main() {
    Case holmesCase = { .count = 0 };

    printf("Welcome to the Sherlock Holmes Clue Tracker!\n");

    addClue(&holmesCase, "Mysterious Footprint", 12.3, 15.4);
    addClue(&holmesCase, "Red Stain on the Wall", 10.0, 14.2);
    addClue(&holmesCase, "Unusual Tome", 14.5, 11.3);
    addClue(&holmesCase, "Dusty Hat", 8.2, 10.8);

    printCaseDetails(holmesCase);

    float currentX, currentY;
    printf("Enter the present coordinates of Sherlock in the format (x y): ");
    scanf("%f %f", &currentX, &currentY);

    findNearestClue(holmesCase, currentX, currentY);
    
    return 0;
}