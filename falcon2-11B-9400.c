//Falcon2-11B DATASET v1.0 Category: Tower of Hanoi Problem ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int size;
    char name[100];
} disk;

void moveDisk(disk* source, disk* destination, disk* intermediate, int n);
void towerOfHanoi(disk* source, disk* destination, disk* intermediate, int n);

int main() {
    disk source[3] = {
        {3, "A"},
        {2, "B"},
        {1, "C"}
    };
    disk destination[3] = {
        {1, "A"},
        {2, "B"},
        {3, "C"}
    };
    disk intermediate[3] = {
        {1, "A"},
        {2, "B"},
        {3, "C"}
    };

    towerOfHanoi(source, destination, intermediate, 3);

    printf("Source:\n");
    for (int i = 0; i < 3; i++) {
        printf("%s\n", source[i].name);
    }

    printf("Destination:\n");
    for (int i = 0; i < 3; i++) {
        printf("%s\n", destination[i].name);
    }

    printf("Intermediate:\n");
    for (int i = 0; i < 3; i++) {
        printf("%s\n", intermediate[i].name);
    }

    return 0;
}

void moveDisk(disk* source, disk* destination, disk* intermediate, int n) {
    if (n == 1) {
        printf("%s is moved from %s to %s.\n", source[0].name, source[0].name, destination[0].name);
        return;
    }

    moveDisk(source, intermediate, destination, n - 1);
    printf("%s is moved from %s to %s.\n", source[0].name, source[0].name, destination[0].name);
    moveDisk(source, destination, intermediate, n - 1);
}

void towerOfHanoi(disk* source, disk* destination, disk* intermediate, int n) {
    moveDisk(source, destination, intermediate, n);
    towerOfHanoi(source, intermediate, destination, n - 1);
    towerOfHanoi(source, destination, intermediate, n - 1);
}