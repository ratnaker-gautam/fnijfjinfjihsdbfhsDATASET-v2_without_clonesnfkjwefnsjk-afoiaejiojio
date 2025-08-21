//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_YEARS 100

// Alien struct
typedef struct {
    int year;
    int success;
} Alien;

// Function prototypes
void generateAliens(Alien aliens[], int numAliens);
int calculateInvasionSuccess(Alien aliens[], int numAliens, int year);

int main() {
    srand(time(NULL));

    Alien aliens[MAX_ALIENS];
    int numAliens = rand() % MAX_ALIENS + 1;
    generateAliens(aliens, numAliens);

    int year = 0;
    while (year < MAX_YEARS) {
        int success = calculateInvasionSuccess(aliens, numAliens, year);
        if (success) {
            printf("The Earth was invaded in the year %d!\n", year);
            break;
        }
        year++;
    }

    return 0;
}

// Generates random aliens
void generateAliens(Alien aliens[], int numAliens) {
    for (int i = 0; i < numAliens; i++) {
        aliens[i].year = rand() % MAX_YEARS;
        aliens[i].success = rand() % 2;
    }
}

// Calculates the success of an alien invasion in a given year
int calculateInvasionSuccess(Alien aliens[], int numAliens, int year) {
    int successCount = 0;
    for (int i = 0; i < numAliens; i++) {
        if (aliens[i].year == year && aliens[i].success) {
            successCount++;
        }
    }
    return successCount >= (numAliens / 2);
}