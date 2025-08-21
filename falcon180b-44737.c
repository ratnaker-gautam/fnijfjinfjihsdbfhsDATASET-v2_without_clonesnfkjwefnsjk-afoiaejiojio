//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 10

typedef struct {
    int id;
    char destination[20];
    int carousel;
    int time_left;
} Bag;

void generate_bags(Bag bags[]) {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        sprintf(bags[i].destination, "Destination %d", rand() % 10 + 1);
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].time_left = rand() % 60 + 1;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d: Destination - %s, Carousel - %d, Time Left - %d seconds\n", bag.id, bag.destination, bag.carousel, bag.time_left);
}

void move_bag(Bag bags[], int from_carousel, int to_carousel) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == from_carousel && bags[i].time_left > 0) {
            bags[i].carousel = to_carousel;
            bags[i].time_left--;
            printf("Moved Bag %d from Carousel %d to Carousel %d\n", bags[i].id, from_carousel, to_carousel);
            break;
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];

    generate_bags(bags);

    int choice;
    do {
        printf("1. Print Bags\n2. Move Bag\n3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                for (int i = 0; i < NUM_BAGS; i++) {
                    print_bag(bags[i]);
                }
                break;
            case 2:
                printf("Enter the carousel number to move the bag from: ");
                int from_carousel;
                scanf("%d", &from_carousel);

                printf("Enter the carousel number to move the bag to: ");
                int to_carousel;
                scanf("%d", &to_carousel);

                move_bag(bags, from_carousel, to_carousel);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 3);

    return 0;
}