//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4

typedef struct {
    int id;
    int carousel;
    int status;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void initialize() {
    int i, j;
    srand(time(NULL));

    for(i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = -1;
        bags[i].status = 0;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
    }

    for(i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = -1;
    }
}

void displayCarousels() {
    int i;
    for(i = 0; i < NUM_CAROUSELS; i++) {
        if(carousels[i]!= -1) {
            printf("Carousel %d: ", i + 1);
            int j;
            for(j = 0; j < NUM_BAGS; j++) {
                if(bags[j].carousel == i + 1) {
                    printf("%d ", bags[j].id);
                }
            }
            printf("\n");
        }
    }
}

void moveBag(int bagId, int fromCarousel, int toCarousel) {
    int i;
    for(i = 0; i < NUM_BAGS; i++) {
        if(bags[i].id == bagId) {
            bags[i].carousel = toCarousel;
            break;
        }
    }

    carousels[fromCarousel - 1] = -1;
    carousels[toCarousel - 1] = bagId;
}

int main() {
    initialize();

    int choice, bagId, fromCarousel, toCarousel;

    while(1) {
        printf("\n");
        printf("1. Display carousels\n");
        printf("2. Move bag\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                displayCarousels();
                break;
            case 2:
                printf("Enter bag ID: ");
                scanf("%d", &bagId);
                printf("Enter current carousel (1-%d): ", NUM_CAROUSELS);
                scanf("%d", &fromCarousel);
                printf("Enter destination carousel (1-%d): ", NUM_CAROUSELS);
                scanf("%d", &toCarousel);

                if(fromCarousel < 1 || fromCarousel > NUM_CAROUSELS || toCarousel < 1 || toCarousel > NUM_CAROUSELS) {
                    printf("Invalid carousel number.\n");
                } else if(bags[bagId - 1].carousel == -1) {
                    printf("Bag not found.\n");
                } else if(bags[bagId - 1].carousel == toCarousel) {
                    printf("Bag already at destination carousel.\n");
                } else {
                    moveBag(bagId, fromCarousel, toCarousel);
                    printf("Bag moved successfully.\n");
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}