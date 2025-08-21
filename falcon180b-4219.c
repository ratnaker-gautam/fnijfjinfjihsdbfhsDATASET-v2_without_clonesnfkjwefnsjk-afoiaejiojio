//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_DESTINATIONS 50
#define MAX_BAG_TYPES 10
#define MAX_BAG_SIZES 5
#define MAX_BAG_COLORS 7
#define BAG_TYPE_DEFAULT 0
#define BAG_SIZE_DEFAULT 0
#define BAG_COLOR_DEFAULT 0

typedef struct {
    int id;
    int destination;
    int bag_type;
    int bag_size;
    int bag_color;
} Bag;

Bag bags[MAX_BAGS];
int num_bags = 0;

void generate_bag(int id, int destination, int bag_type, int bag_size, int bag_color) {
    bags[num_bags].id = id;
    bags[num_bags].destination = destination;
    bags[num_bags].bag_type = bag_type;
    bags[num_bags].bag_size = bag_size;
    bags[num_bags].bag_color = bag_color;
    num_bags++;
}

void print_bag(int id) {
    int i;
    for (i = 0; i < num_bags; i++) {
        if (bags[i].id == id) {
            printf("Bag ID: %d\n", id);
            printf("Destination: %d\n", bags[i].destination);
            printf("Bag Type: %d\n", bags[i].bag_type);
            printf("Bag Size: %d\n", bags[i].bag_size);
            printf("Bag Color: %d\n", bags[i].bag_color);
            break;
        }
    }
}

int main() {
    int i, j, k;
    srand(time(NULL));

    for (i = 1; i <= MAX_DESTINATIONS; i++) {
        generate_bag(i, i, BAG_TYPE_DEFAULT, BAG_SIZE_DEFAULT, BAG_COLOR_DEFAULT);
    }

    for (i = 0; i < num_bags; i++) {
        bags[i].bag_type = rand() % MAX_BAG_TYPES;
        bags[i].bag_size = rand() % MAX_BAG_SIZES;
        bags[i].bag_color = rand() % MAX_BAG_COLORS;
    }

    printf("Baggage Handling Simulation\n");
    printf("===========================\n");

    while (1) {
        printf("Enter ID of the bag to search: ");
        scanf("%d", &k);
        print_bag(k);
    }

    return 0;
}