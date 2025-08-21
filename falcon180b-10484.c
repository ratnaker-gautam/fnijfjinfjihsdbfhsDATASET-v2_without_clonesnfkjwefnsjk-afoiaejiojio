//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define maximum string length
#define MAX_STRING_LENGTH 100

// Define structure for a knight
typedef struct {
    char name[MAX_STRING_LENGTH];
    int age;
    int strength;
} Knight;

// Function to initialize a knight with default values
void init_knight(Knight* knight) {
    strcpy(knight->name, "Unknown");
    knight->age = 0;
    knight->strength = 0;
}

// Function to compare two knights by strength
int compare_knights(const void* a, const void* b) {
    const Knight* knightA = (const Knight*)a;
    const Knight* knightB = (const Knight*)b;

    if (knightA->strength > knightB->strength) {
        return 1;
    } else if (knightA->strength < knightB->strength) {
        return -1;
    } else {
        return 0;
    }
}

// Function to print a list of knights sorted by strength
void print_knights(Knight knights[], int num_knights) {
    qsort(knights, num_knights, sizeof(Knight), compare_knights);

    printf("Mightiest Knights in the Realm:\n");
    for (int i = 0; i < num_knights; i++) {
        printf("%s, age %d, strength %d\n", knights[i].name, knights[i].age, knights[i].strength);
    }
}

int main() {
    Knight knights[] = {{"Sir Lancelot", 35, 90}, {"Sir Galahad", 28, 85}, {"Sir Percival", 32, 80}, {"Sir Gawain", 25, 95}};
    int num_knights = sizeof(knights) / sizeof(Knight);

    print_knights(knights, num_knights);

    return 0;
}