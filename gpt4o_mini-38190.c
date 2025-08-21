//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// A noble structure to represent a knight's quest for valor
typedef struct Knight {
    char name[20];
    int strength;
    int agility;
    int armor;
} Knight;

// Function to create a knight
Knight create_knight(const char *name, int strength, int agility, int armor) {
    Knight knight;
    snprintf(knight.name, sizeof(knight.name), "%s", name);
    knight.strength = strength;
    knight.agility = agility;
    knight.armor = armor;
    return knight;
}

// Function for knights to joust with each other
int joust(Knight *knight1, Knight *knight2) {
    int knight1_power = knight1->strength + knight1->agility - knight2->armor;
    int knight2_power = knight2->strength + knight2->agility - knight1->armor;

    if(knight1_power > knight2_power) {
        return 1; // Knight 1 wins
    } else if(knight2_power > knight1_power) {
        return 2; // Knight 2 wins
    } else {
        return 0; // It's a tie
    }
}

// Function to benchmark the performance of jousting
void benchmark_jousting(int iterations) {
    Knight knightA = create_knight("Sir Lancelot", 80, 70, 60);
    Knight knightB = create_knight("Sir Gawain", 75, 75, 65);

    clock_t start, end;
    double cpu_time_used;

    start = clock();
    for(int i = 0; i < iterations; i++) {
        joust(&knightA, &knightB);
    }
    end = clock();
    
    cpu_time_used = ((double)(end - start)) / CLOCKS_PER_SEC;
    printf("Jousting a total of %d times took %f seconds\n", iterations, cpu_time_used);
}

int main() {
    printf("Welcome to the Grand Tournament of Knights!\n");
    printf("Prepare yourself for a series of noble jousts...\n");

    int joust_iterations = 1000000; // A million jousts for glory and honor
    benchmark_jousting(joust_iterations);

    printf("The tournament has concluded, may the bravest knight live in glory!\n");
    
    return 0;
}