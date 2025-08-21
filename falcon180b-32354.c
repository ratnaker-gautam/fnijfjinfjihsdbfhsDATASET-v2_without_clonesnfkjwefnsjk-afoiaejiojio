//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 50
#define NUM_CAROUSELS 5
#define BAG_SIZE 10
#define CAROUSEL_SIZE 20

// Structure for baggage
typedef struct {
    int id;
    int carousel;
    int status;
} Baggage;

// Array of baggage
Baggage bags[NUM_BAGS];

// Function to initialize baggage array
void initBags() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].status = 0;
    }
}

// Function to print baggage array
void printBags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("%d - Carousel %d, Status %d\n", bags[i].id, bags[i].carousel, bags[i].status);
    }
}

// Function to move baggage to next carousel
void moveBags() {
    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].status == 1) {
            bags[i].status = 0;
            j = (bags[i].carousel + 1) % NUM_CAROUSELS;
            while (j == bags[i].carousel || isFull(j)) {
                j = (j + 1) % NUM_CAROUSELS;
            }
            bags[i].carousel = j;
        }
    }
}

// Function to check if carousel is full
int isFull(int carousel) {
    int count = 0;
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == carousel && bags[i].status == 1) {
            count++;
        }
    }
    return count >= CAROUSEL_SIZE;
}

int main() {
    int i, choice;
    char cont;

    initBags();

    do {
        system("clear");
        printf("Airport Baggage Handling Simulation\n");
        printBags();
        printf("\n");
        printf("1. Move baggage to next carousel\n");
        printf("2. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                moveBags();
                break;
            case 2:
                cont = 'n';
                break;
            default:
                printf("Invalid choice!\n");
        }

        if (cont == 'y') {
            system("clear");
        }

    } while (cont == 'y');

    return 0;
}