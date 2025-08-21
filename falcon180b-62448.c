//Falcon-180B DATASET v1.0 Category: Sorting ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

// Define a struct to represent a knight
typedef struct {
    char name[50];
    int age;
    float height;
} Knight;

// Function to compare two knights based on their age
int compare_age(const void *a, const void *b) {
    const Knight *knight_a = a;
    const Knight *knight_b = b;

    if (knight_a->age < knight_b->age) {
        return -1;
    } else if (knight_a->age > knight_b->age) {
        return 1;
    } else {
        return 0;
    }
}

// Function to compare two knights based on their height
int compare_height(const void *a, const void *b) {
    const Knight *knight_a = a;
    const Knight *knight_b = b;

    if (knight_a->height < knight_b->height) {
        return -1;
    } else if (knight_a->height > knight_b->height) {
        return 1;
    } else {
        return 0;
    }
}

int main() {
    // Initialize an array of knights
    Knight knights[5] = {{"Sir Lancelot", 30, 1.8},
                        {"Sir Gawain", 25, 1.9},
                        {"Sir Percival", 35, 1.7},
                        {"Sir Galahad", 28, 1.8},
                        {"Sir Tristan", 32, 1.7}};

    // Sort the array of knights by age
    qsort(knights, 5, sizeof(Knight), compare_age);

    // Print the sorted array of knights
    printf("Knights sorted by age:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s is %d years old and %.2f meters tall.\n", knights[i].name, knights[i].age, knights[i].height);
    }

    // Sort the array of knights by height
    qsort(knights, 5, sizeof(Knight), compare_height);

    // Print the sorted array of knights
    printf("\nKnights sorted by height:\n");
    for (int i = 0; i < 5; i++) {
        printf("%s is %d years old and %.2f meters tall.\n", knights[i].name, knights[i].age, knights[i].height);
    }

    return 0;
}