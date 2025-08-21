//LLAMA2-13B DATASET v1.0 Category: Sorting ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

// Structure to hold a single item in the list
typedef struct {
    char name[MAX_LENGTH];
    int age;
} item_t;

// Function to sort the list of items
void sort_list(item_t* list, int size) {
    int i, j, temp;

    // Loop through the list and swap adjacent items if they are not in order
    for (i = 0; i < size - 1; i++) {
        for (j = i + 1; j < size; j++) {
            if (strcmp(list[i].name, list[j].name) > 0) {
                temp = list[i].age;
                list[i].age = list[j].age;
                list[j].age = temp;
                strcpy(list[i].name, list[j].name);
                strcpy(list[j].name, list[i].name);
            }
        }
    }
}

// Function to print the sorted list
void print_list(item_t* list, int size) {
    int i;

    for (i = 0; i < size; i++) {
        printf("%s %d\n", list[i].name, list[i].age);
    }
}

int main() {
    // Define a list of items
    item_t list[5] = {
        {"Alice", 25},
        {"Bob", 30},
        {"Charlie", 35},
        {"David", 20},
        {"Eve", 40}
    };

    // Sort the list
    sort_list(list, sizeof(list) / sizeof(list[0]));

    // Print the sorted list
    print_list(list, sizeof(list) / sizeof(list[0]));

    return 0;
}