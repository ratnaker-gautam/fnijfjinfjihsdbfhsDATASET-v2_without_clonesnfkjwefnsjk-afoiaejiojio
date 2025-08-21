//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SORT_MAX 1000

struct person {
    char name[50];
    int age;
};

void swap(struct person *a, struct person *b) {
    struct person temp = *a;
    *a = *b;
    *b = temp;
}

int compare(const void *a, const void *b) {
    struct person *personA = (struct person *)a;
    struct person *personB = (struct person *)b;

    if (personA->age < personB->age) {
        return -1;
    } else if (personA->age > personB->age) {
        return 1;
    } else {
        return strcmp(personA->name, personB->name);
    }
}

int main() {
    struct person arr[SORT_MAX];
    int i, j, k;

    // Generate a random array of struct person
    for (i = 0; i < SORT_MAX; i++) {
        struct person *person = &arr[i];
        person->name[0] = 'A' + (rand() % 26);
        person->age = (rand() % 100) + 1;
    }

    // Shuffle the array
    for (i = 0; i < SORT_MAX - 1; i++) {
        for (j = i + 1; j < SORT_MAX; j++) {
            k = rand() % (j - i) + i;
            swap(&arr[k], &arr[j]);
        }
    }

    // Sort the array using quicksort
    qsort(arr, SORT_MAX, sizeof(struct person), compare);

    // Print the sorted array
    for (i = 0; i < SORT_MAX; i++) {
        printf("%s %d\n", arr[i].name, arr[i].age);
    }

    return 0;
}