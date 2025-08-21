//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 20

// Structure to hold a name and its frequency
typedef struct {
    char name[MAX_NAME_LENGTH];
    int frequency;
} name_frequency;

// Function to sort names based on frequency
void sort_names(name_frequency names[], int count) {
    int i, j, min_index;
    name_frequency min;

    // Step 1: Find the smallest frequency
    min.frequency = names[0].frequency;
    min.name[0] = names[0].name[0];
    for (i = 1; i < count; i++) {
        if (names[i].frequency < min.frequency) {
            min.frequency = names[i].frequency;
            min.name[0] = names[i].name[0];
        }
    }

    // Step 2: Swap the smallest name with the first name
    for (i = 0; i < count - 1; i++) {
        if (names[i].frequency == min.frequency) {
            swap(names[i].name, min.name);
            names[i].frequency = min.frequency;
        }
    }

    // Step 3: Repeat Step 1 and Step 2 until the list is sorted
    for (i = 0; i < count - 1; i++) {
        min_index = i;
        for (j = i + 1; j < count; j++) {
            if (names[j].frequency < names[min_index].frequency) {
                min_index = j;
            }
        }
        if (min_index != i) {
            swap(names[i].name, names[min_index].name);
            names[i].frequency = names[min_index].frequency;
        }
    }
}

// Function to swap two strings
void swap(char *a, char *b) {
    char temp[20];
    strcpy(temp, a);
    strcpy(a, b);
    strcpy(b, temp);
}

int main() {
    int i, count;
    name_frequency names[5];

    // Read the names and their frequencies from the user
    printf("Enter the names and their frequencies ( separated by a space): ");
    for (i = 0; i < 5; i++) {
        scanf("%19s%d", names[i].name, &names[i].frequency);
    }

    // Sort the names based on their frequencies
    sort_names(names, 5);

    // Print the sorted names and their frequencies
    printf("The sorted list of names and their frequencies is:\n");
    for (i = 0; i < 5; i++) {
        printf("%-19s %d\n", names[i].name, names[i].frequency);
    }

    return 0;
}