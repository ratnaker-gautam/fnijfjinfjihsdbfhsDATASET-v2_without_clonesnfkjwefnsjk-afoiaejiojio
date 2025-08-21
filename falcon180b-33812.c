//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DEST 10
#define NUM_CAROUSELS 5

typedef struct {
    int id;
    int dest;
    char *status;
} Bag;

Bag bags[NUM_BAGS];
char dest_names[NUM_DEST][10];
int carousel_count[NUM_CAROUSELS];

void init() {
    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].dest = rand() % NUM_DEST + 1;
        bags[i].status = "Checked In";
    }
    for (i = 0; i < NUM_DEST; i++) {
        sprintf(dest_names[i], "Dest %d", i + 1);
    }
    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousel_count[i] = 0;
    }
}

void print_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("%d -> %s -> %s\n", bags[i].id, dest_names[bags[i].dest - 1], bags[i].status);
    }
}

void sort_bags(int (*compare)(const void *, const void *)) {
    qsort(bags, NUM_BAGS, sizeof(Bag), compare);
}

int compare_dest(const void *a, const void *b) {
    return *(int *)a - *(int *)b;
}

int main() {
    int choice;
    srand(time(NULL));
    init();

    while (1) {
        printf("1. Check In\n2. Sort by Destination\n3. Print Bags\n4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter Bag ID: ");
                int id = rand() % NUM_BAGS + 1;
                while (bags[id - 1].status!= "Checked In") {
                    id = rand() % NUM_BAGS + 1;
                }
                bags[id - 1].status = "Checked In";
                break;
            case 2:
                sort_bags(compare_dest);
                break;
            case 3:
                print_bags();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}