//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 10
#define BAG_SIZE 50

typedef struct {
    int id;
    int carousel;
    int destination;
} Bag;

void init_bags(Bag bags[NUM_BAGS]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = -1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
    }
}

void print_bags(Bag bags[NUM_BAGS]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Carousel %d, Destination %d\n", bags[i].id, bags[i].carousel, bags[i].destination);
    }
}

void move_bag(Bag bags[NUM_BAGS], int src_carousel, int dest_carousel) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == src_carousel && bags[i].destination == dest_carousel) {
            bags[i].carousel = dest_carousel;
            printf("Moved bag %d from carousel %d to carousel %d\n", bags[i].id, src_carousel, dest_carousel);
            return;
        }
    }
    printf("No bag found for move from carousel %d to carousel %d\n", src_carousel, dest_carousel);
}

int main() {
    Bag bags[NUM_BAGS];
    init_bags(bags);
    print_bags(bags);

    int src_carousel, dest_carousel;
    printf("Enter source carousel: ");
    scanf("%d", &src_carousel);
    printf("Enter destination carousel: ");
    scanf("%d", &dest_carousel);

    move_bag(bags, src_carousel, dest_carousel);

    print_bags(bags);

    return 0;
}