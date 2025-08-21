//MISTRAL-7B DATASET v1.0 Category: Arithmetic ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_KNIGHTS 10
#define MAX_TREE 50
#define MIN_MAGIC_NUMBER 1
#define MAX_MAGIC_NUMBER 100

typedef struct Knight {
    int knight_number;
    int magic_power;
} Knight;

typedef struct Tree {
    int tree_number;
    int magic_number;
} Tree;

void generate_magic_numbers(Tree *trees, int size) {
    for (int i = 0; i < size; i++) {
        trees[i].magic_number = rand() % (MAX_MAGIC_NUMBER - MIN_MAGIC_NUMBER + 1) + MIN_MAGIC_NUMBER;
    }
}

void find_magic_tree(Knight *knight, Tree *trees, int knight_size, int tree_size) {
    for (int i = 0; i < tree_size; i++) {
        if (trees[i].magic_number == knight->knight_number) {
            knight->magic_power = trees[i].tree_number;
            printf("Knight %d found magic tree with number %d, granted power %d.\n", knight->knight_number, trees[i].tree_number, knight->magic_power);
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    Knight knights[MAX_KNIGHTS];
    Tree trees[MAX_TREE];

    generate_magic_numbers(trees, MAX_TREE);

    for (int i = 0; i < MAX_KNIGHTS; i++) {
        knights[i].knight_number = i + 1;
        find_magic_tree(&knights[i], trees, MAX_TREE, MAX_TREE);
    }

    for (int i = 0; i < MAX_KNIGHTS; i++) {
        printf("Knight %d has power %d.\n", knights[i].knight_number, knights[i].magic_power);
    }

    return 0;
}