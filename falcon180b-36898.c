//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 3

typedef struct {
    int id;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS][BAG_SIZE];

void generate_bags() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS;
    }
}

void print_carousel(int carousel_num) {
    int i;
    printf("Carousel %d:\n", carousel_num);
    for (i = 0; i < BAG_SIZE; i++) {
        if (carousels[carousel_num][i]!= -1) {
            printf("Bag %d -> %d\n", carousels[carousel_num][i], bags[carousels[carousel_num][i]].destination);
        } else {
            printf("Empty\n");
        }
    }
}

void move_bag(int from_carousel, int to_carousel) {
    int i;
    for (i = 0; i < BAG_SIZE; i++) {
        if (carousels[from_carousel][i] == bags[from_carousel].id) {
            carousels[from_carousel][i] = -1;
            carousels[to_carousel][0] = bags[from_carousel].id;
            bags[from_carousel].destination = to_carousel;
            return;
        }
    }
}

int main() {
    int i, j, choice;
    generate_bags();
    printf("Initial distribution:\n");
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d -> %d\n", bags[i].id, bags[i].destination);
    }
    while (1) {
        printf("\nChoose an operation:\n1. Move bag\n2. Print carousels\n3. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                printf("Enter source carousel: ");
                scanf("%d", &i);
                printf("Enter destination carousel: ");
                scanf("%d", &j);
                move_bag(i, j);
                break;
            case 2:
                printf("Carousels:\n");
                for (i = 0; i < NUM_CAROUSELS; i++) {
                    print_carousel(i);
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }
    return 0;
}