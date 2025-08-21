//LLAMA2-13B DATASET v1.0 Category: Searching algorithm ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LEN 20
#define MAX_AGE 100

struct person {
    char name[MAX_NAME_LEN];
    int age;
};

void search(struct person *arr, int size, char *name) {
    int i, j, k;
    int min = 0;
    int max = size - 1;

    while (min <= max) {
        j = (min + max) / 2;
        if (strcmp(arr[j].name, name) == 0) {
            printf("Found %s at index %d\n", name, j);
            return;
        }

        if (strcmp(arr[j].name, name) < 0) {
            min = j + 1;
        } else {
            max = j - 1;
        }
    }

    printf("Not found\n");
}

int main() {
    struct person arr[5] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 35},
        {"David", 40},
        {"Eve", 45}
    };

    char name[] = "Bob";
    int size = sizeof(arr) / sizeof(arr[0]);

    search(arr, size, name);

    return 0;
}