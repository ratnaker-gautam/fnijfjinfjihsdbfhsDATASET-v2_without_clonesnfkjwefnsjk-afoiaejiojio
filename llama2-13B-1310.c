//LLAMA2-13B DATASET v1.0 Category: Database querying ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 1024
#define MAGIC_NUMBER 42

struct Person {
    char name[50];
    int age;
    float height;
};

void initArray(struct Person arr[50], int size) {
    int i;
    for (i = 0; i < size; i++) {
        sprintf(arr[i].name, "Person %d", i);
        arr[i].age = i % 2 == 0 ? 25 : 35;
        arr[i].height = (float)rand() / RAND_MAX * 10.0 + 1.5;
    }
}

void printArray(struct Person arr[50], int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%s is %d years old and %f tall\n", arr[i].name, arr[i].age, arr[i].height);
    }
}

void shuffleArray(struct Person arr[50], int size) {
    int i, j, temp;
    for (i = 0; i < size; i++) {
        for (j = i + 1; j < size; j++) {
            temp = arr[i].age;
            arr[i].age = arr[j].age;
            arr[j].age = temp;
            temp = arr[i].height;
            arr[i].height = arr[j].height;
            arr[j].height = temp;
        }
    }
}

int main() {
    struct Person arr[50];
    int size = 50;

    // Initialize the array
    initArray(arr, size);

    // Shuffle the array
    shuffleArray(arr, size);

    // Print the array
    printArray(arr, size);

    return 0;
}