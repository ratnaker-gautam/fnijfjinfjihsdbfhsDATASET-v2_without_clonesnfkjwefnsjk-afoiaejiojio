//Falcon-180B DATASET v1.0 Category: Greedy Algorithms ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_BACKPACK_SIZE 50

typedef struct {
    char name[20];
    int weight;
    int value;
} Item;

int compare(const void *a, const void *b) {
    return (*(Item*)b).value - (*(Item*)a).value;
}

int main() {
    srand(time(NULL));
    Item items[MAX_ITEMS];
    int num_items = 0;
    int backpack_size = rand() % MAX_BACKPACK_SIZE + 1;
    int backpack_weight = 0;

    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].weight = rand() % 20 + 1;
        items[i].value = rand() % 50 + 1;
        if (items[i].weight <= backpack_size) {
            num_items++;
        }
    }

    qsort(items, num_items, sizeof(Item), compare);

    printf("In a post-apocalyptic world, you find yourself scavenging for supplies.\n");
    printf("You come across a pile of items that may be useful to you.\n");
    printf("However, your backpack can only hold %d pounds.\n", backpack_size);

    for (int i = 0; i < num_items && backpack_weight < backpack_size; i++) {
        printf("You find a %s weighing %d pounds and worth $%d.\n", items[i].name, items[i].weight, items[i].value);
        if (backpack_weight + items[i].weight <= backpack_size) {
            backpack_weight += items[i].weight;
            printf("You decide to take it and add it to your backpack.\n");
        } else {
            printf("Unfortunately, it's too heavy to carry.\n");
        }
    }

    if (backpack_weight == 0) {
        printf("You leave empty-handed.\n");
    } else {
        printf("You leave with %d pounds of supplies in your backpack.\n", backpack_weight);
    }

    return 0;
}