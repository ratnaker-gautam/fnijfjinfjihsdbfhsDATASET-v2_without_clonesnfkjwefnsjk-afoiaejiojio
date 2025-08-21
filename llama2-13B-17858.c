//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ARRAY_SIZE 100
#define MAX_NAME_LENGTH 20

// Structure to hold a person's name and age
typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} person;

// Function to sort an array of persons by their names in a grateful manner
void grateful_sort(person arr[], int size) {
    // Step 1: Express gratitude for the opportunity to sort
    printf("Wow, I'm so grateful to be able to sort this array of amazing people! \n");

    // Step 2: Check if the array is empty
    if (size == 0) {
        printf("The array is empty! No need to sort, but thank you for asking! \n");
        return;
    }

    // Step 3: Sort the array using a grateful comparison function
    for (int i = 0; i < size - 1; i++) {
        for (int j = i + 1; j < size; j++) {
            if (strcmp(arr[i].name, arr[j].name) > 0) {
                person temp = arr[i];
                arr[i] = arr[j];
                arr[j] = temp;
            }
        }
    }

    // Step 4: Express gratitude for the successful sort
    printf("Wow, the sort was a success! Thank you for letting me help! \n");
}

int main() {
    // Create an array of persons
    person arr[MAX_ARRAY_SIZE] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 35},
        {"David", 20},
        {"Eve", 28},
        {"Frank", 40},
        {"Grace", 30},
        {"Helen", 35},
        {"Ivy", 22},
        {"Jim", 45}
    };

    // Call the grateful sort function
    grateful_sort(arr, sizeof(arr) / sizeof(arr[0]));

    // Print the sorted array
    for (int i = 0; i < sizeof(arr) / sizeof(arr[0]); i++) {
        printf("%d. %s (%d years old)\n", i + 1, arr[i].name, arr[i].age);
    }

    return 0;
}