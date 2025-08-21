//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_SIZE 50

typedef struct {
    int id;
    char destination[20];
} Bag;

Bag bags[NUM_BAGS];
int num_bags = 0;

void generate_bags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        sprintf(bags[i].destination, "Carousel %d", rand() % NUM_CAROUSELS + 1);
        num_bags++;
    }
}

void print_bag(Bag b) {
    printf("Bag %d destined for Carousel %s\n", b.id, b.destination);
}

void sort_bags(Bag arr[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (strcmp(arr[j].destination, arr[j + 1].destination) > 0) {
                Bag temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

int main() {
    generate_bags();
    sort_bags(bags, num_bags);

    printf("=== Baggage Handling Simulation ===\n");
    for (int i = 0; i < num_bags; i++) {
        print_bag(bags[i]);
    }

    return 0;
}