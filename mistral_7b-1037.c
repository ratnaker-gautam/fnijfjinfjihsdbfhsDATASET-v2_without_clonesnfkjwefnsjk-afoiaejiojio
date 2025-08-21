//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define MAX_TREE_HEIGHT 100
#define MAX_TREE_COUNT 1000
#define PI 3.14159265358979323846

typedef struct Tree {
    int id;
    float height;
    float x;
    float y;
} Tree;

void generateTrees(Tree *trees, int treeCount) {
    for (int i = 0; i < treeCount; i++) {
        trees[i].id = i + 1;
        trees[i].height = (float) rand() / RAND_MAX * MAX_TREE_HEIGHT;
        trees[i].x = (float) rand() / RAND_MAX * 10.0;
        trees[i].y = (float) sin(i * PI / 180.0) * 5.0 + (float) cos(i * PI / 180.0) * 5.0;
    }
}

float averageTreeHeight(Tree trees[], int treeCount) {
    float sum = 0.0;
    for (int i = 0; i < treeCount; i++) {
        sum += trees[i].height;
    }
    return sum / treeCount;
}

void printTree(Tree tree) {
    printf("Tree %d: Height %.2f, Position (%.2f, %.2f)\n", tree.id, tree.height, tree.x, tree.y);
}

int main() {
    srand(time(NULL));

    Tree trees[MAX_TREE_COUNT];
    int treeCount = MAX_TREE_COUNT;

    printf("Welcome to The Enchanted Forest of Numbers!\n");
    generateTrees(trees, treeCount);

    printf("\nGenerating %d trees...\n", treeCount);

    clock_t begin = clock();
    generateTrees(trees, treeCount);
    clock_t end = clock();

    double time_spent = (double)(end - begin) / CLOCKS_PER_SEC;
    printf("\nGenerated trees in %.6fs\n", time_spent);

    printf("\nListing all trees:\n");

    for (int i = 0; i < treeCount; i++) {
        printTree(trees[i]);
    }

    float avgTreeHeight = averageTreeHeight(trees, treeCount);
    printf("\nAverage tree height: %.2f\n", avgTreeHeight);

    return 0;
}