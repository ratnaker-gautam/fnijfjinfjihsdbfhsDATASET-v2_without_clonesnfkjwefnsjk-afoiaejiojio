//GEMINI-pro DATASET v1.0 Category: Recursive ; Style: imaginative
#include <stdio.h>

// The Enchanted Forest
void explore(char *path) {
    if (*path == '\0') { // No path left to explore
        printf("Reached the clearing!\n");
        return;
    }

    printf("Taking step %c\n", *path);

    if (*path == 'N') { // North
        explore(path + 1);
    } else if (*path == 'E') { // East
        explore(path + 1);
    } else if (*path == 'S') { // South
        explore(path + 1);
    } else if (*path == 'W') { // West
        explore(path + 1);
    }

    printf("Returning from step %c\n", *path);
}

// The Mysterious Cave
void traverse(char *cave, int depth) {
    if (*cave == '\0') { // No more cave to traverse
        printf("Reached the end of the cave!\n");
        return;
    }

    printf("Exploring depth %d, with path %s\n", depth, cave);

    if (*cave == 'L') { // Left
        traverse(cave + 1, depth + 1);
    } else if (*cave == 'R') { // Right
        traverse(cave + 1, depth + 1);
    } else if (*cave == 'U') { // Up
        traverse(cave + 1, depth - 1);
    } else if (*cave == 'D') { // Down
        traverse(cave + 1, depth + 1);
    }

    printf("Returning from depth %d, with path %s\n", depth, cave);
}

// The Enchanted Garden
void grow(int size, int petals) {
    if (size <= 0) { // No more flower to grow
        printf("Flower fully bloomed with %d petals!\n", petals);
        return;
    }

    printf("Growing a flower with %d petals and %d size\n", petals, size);

    grow(size - 1, petals + 1);

    printf("Flower shriveled a bit, now has %d petals and %d size\n", petals - 1, size + 1);
}

int main() {
    // Explore the Enchanted Forest
    explore("NENENEENN");

    // Traverse the Mysterious Cave
    traverse("LRULLRL", 0);

    // Grow the Enchanted Garden
    grow(5, 0);

    return 0;
}