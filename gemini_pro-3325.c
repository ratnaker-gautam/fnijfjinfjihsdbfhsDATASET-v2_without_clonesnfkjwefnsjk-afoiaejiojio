//GEMINI-pro DATASET v1.0 Category: Memory management ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

// A tranquil forest of pointers
struct Tree {
    char *name;
    struct Tree *left, *right;
};

// Create a new tree with a given name
struct Tree *createTree(char *name) {
    struct Tree *tree = malloc(sizeof(struct Tree));
    if (!tree) {
        printf("Out of memory!\n");
        return NULL;
    }
    tree->name = strdup(name);
    tree->left = NULL;
    tree->right = NULL;
    return tree;
}

// Release the memory associated with a tree
void destroyTree(struct Tree *tree) {
    if (!tree) {
        return;
    }
    free(tree->name);
    free(tree->left);
    free(tree->right);
    free(tree);
}

// Print the names of all the trees in a forest
void printForest(struct Tree *forest) {
    if (!forest) {
        return;
    }
    printf("%s\n", forest->name);
    printForest(forest->left);
    printForest(forest->right);
}

// Grow a forest of trees with randomly generated names
struct Tree *growForest(int numTrees) {
    if (numTrees <= 0) {
        return NULL;
    }
    struct Tree *forest = createTree("Root");
    for (int i = 0; i < numTrees; i++) {
        char name[10];
        sprintf(name, "Tree%d", i);
        struct Tree *tree = createTree(name);
        if (!tree) {
            destroyForest(forest);
            return NULL;
        }
        int leftOrRight = rand() % 2;
        if (leftOrRight) {
            forest->left = tree;
        } else {
            forest->right = tree;
        }
    }
    return forest;
}

// Destroy a forest of trees
void destroyForest(struct Tree *forest) {
    if (!forest) {
        return;
    }
    destroyForest(forest->left);
    destroyForest(forest->right);
    destroyTree(forest);
}

int main() {
    // Create a forest of 100 trees
    struct Tree *forest = growForest(100);
    if (!forest) {
        printf("Could not create forest!\n");
        return EXIT_FAILURE;
    }

    // Print the names of all the trees in the forest
    printf("The forest:\n");
    printForest(forest);

    // Destroy the forest
    destroyForest(forest);
    printf("Forest destroyed.\n");

    return EXIT_SUCCESS;
}