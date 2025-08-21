//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of stars in the universe
#define MAX_STARS 1000

// Define the structure of a star
typedef struct {
    int x;
    int y;
    int z;
    int size;
    int color;
} Star;

// Function to generate a random star
Star generate_star() {
    Star star;
    star.x = rand() % 100;
    star.y = rand() % 100;
    star.z = rand() % 100;
    star.size = rand() % 10 + 1;
    star.color = rand() % 7;
    return star;
}

// Function to print a star
void print_star(Star star) {
    printf("Star at (%d,%d,%d) with size %d and color %d\n", star.x, star.y, star.z, star.size, star.color);
}

// Function to generate the universe
void generate_universe(Star stars[]) {
    srand(time(NULL));
    for (int i = 0; i < MAX_STARS; i++) {
        stars[i] = generate_star();
    }
}

// Function to explore the universe
void explore_universe(Star stars[]) {
    int choice;
    while (1) {
        printf("What would you like to do?\n");
        printf("1. Print a star\n");
        printf("2. Move to a star\n");
        printf("3. Exit\n");
        scanf("%d", &choice);
        if (choice == 1) {
            int index;
            printf("Enter the index of the star: ");
            scanf("%d", &index);
            if (index >= 0 && index < MAX_STARS) {
                print_star(stars[index]);
            } else {
                printf("Invalid index.\n");
            }
        } else if (choice == 2) {
            int index;
            printf("Enter the index of the star: ");
            scanf("%d", &index);
            if (index >= 0 && index < MAX_STARS) {
                printf("You have moved to star %d.\n", index);
            } else {
                printf("Invalid index.\n");
            }
        } else if (choice == 3) {
            break;
        } else {
            printf("Invalid choice.\n");
        }
    }
}

int main() {
    Star stars[MAX_STARS];
    generate_universe(stars);
    explore_universe(stars);
    return 0;
}