//LLAMA2-13B DATASET v1.0 Category: Phone Book ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_NAME_LENGTH 50
#define MAX_PHONE_NUMBER_LENGTH 20

struct person {
    char name[MAX_NAME_LENGTH];
    char phoneNumber[MAX_PHONE_NUMBER_LENGTH];
};

void insert(struct person *arr, int size, char *name, char *phoneNumber) {
    int i;

    for (i = 0; i < size; i++) {
        if (strcmp(arr[i].name, name) > 0) {
            break;
        }
    }

    if (i == size) {
        printf("Name already exists in the phone book.\n");
        return;
    }

    strcpy(arr[i].name, name);
    strcpy(arr[i].phoneNumber, phoneNumber);
}

void search(struct person *arr, int size, char *name) {
    int i;

    for (i = 0; i < size; i++) {
        if (strcmp(arr[i].name, name) == 0) {
            printf("Found phone number: %s\n", arr[i].phoneNumber);
            return;
        }
    }

    printf("Name not found in the phone book.\n");
}

int main() {
    struct person arr[10];
    int size = 0;

    // Insertion examples
    insert(arr, size, "John Doe", "555-1234");
    insert(arr, size, "Jane Doe", "555-5678");
    insert(arr, size, "Bob Smith", "555-9012");

    // Search examples
    search(arr, size, "John Doe");
    search(arr, size, "Jane Doe");
    search(arr, size, "Bob Smith");

    return 0;
}