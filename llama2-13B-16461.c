//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to hold the data to be sorted
struct Person {
    int age;
    char name[20];
};

// Define a function to compare two Person structs
int cmp(const void *a, const void *b) {
    const struct Person *personA = a;
    const struct Person *personB = b;

    // Compare the ages
    if (personA->age < personB->age) {
        return -1;
    } else if (personA->age > personB->age) {
        return 1;
    }

    // If the ages are equal, compare the names
    return strcmp(personA->name, personB->name);
}

int main() {
    // Define some data to be sorted
    struct Person data[5] = {
        {25, "Alice"},
        {30, "Bob"},
        {35, "Charlie"},
        {20, "David"},
        {40, "Eve"}
    };

    // Initialize the number of comparisons
    int comparisons = 0;

    // Sort the data using the cmp function
    qsort(data, 5, sizeof(struct Person), cmp);

    // Print the sorted data
    for (int i = 0; i < 5; i++) {
        printf("%d. %s\n", i + 1, data[i].name);
    }

    // Print the number of comparisons
    printf("Comparisons: %d\n", comparisons);

    return 0;
}