//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 10
#define NUM_CAROUSELS 3
#define BAG_SIZE 50

typedef struct {
    int carousel;
    int position;
    char destination[20];
    char color[10];
    char shape[10];
} Bag;

void generateBags(Bag bags[]) {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].position = rand() % 10;
        sprintf(bags[i].destination, "City %d", rand() % 10 + 1);
        sprintf(bags[i].color, "Color %d", rand() % 7 + 1);
        sprintf(bags[i].shape, "Shape %d", rand() % 5 + 1);
    }
}

void printBag(Bag bag) {
    printf("Bag at carousel %d, position %d\n", bag.carousel, bag.position);
    printf("Destination: %s\n", bag.destination);
    printf("Color: %s\n", bag.color);
    printf("Shape: %s\n\n", bag.shape);
}

void moveBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].position == 0) {
            printf("Bag %d has reached its destination at carousel %d\n", i + 1, bags[i].carousel);
        } else {
            bags[i].position--;
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);

    int choice;
    do {
        printf("Welcome to the Airport Baggage Handling Simulation!\n");
        printf("Please choose an option:\n");
        printf("1. Print bag information\n");
        printf("2. Move bags\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                for (int i = 0; i < NUM_BAGS; i++) {
                    printBag(bags[i]);
                }
                break;
            case 2:
                moveBags(bags);
                break;
            case 3:
                printf("Thank you for using our Airport Baggage Handling Simulation!\n");
                break;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    } while (choice!= 3);

    return 0;
}