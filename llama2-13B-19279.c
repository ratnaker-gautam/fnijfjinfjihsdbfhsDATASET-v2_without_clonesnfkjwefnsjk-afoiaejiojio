//LLAMA2-13B DATASET v1.0 Category: Game ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_NAME_LEN 20
#define MAX_AGE 100

// Structure to store information about a person
typedef struct {
    char name[MAX_NAME_LEN];
    int age;
} person;

// Function to print a list of people
void print_list(person *list, int len) {
    int i;
    for (i = 0; i < len; i++) {
        printf("%d. %s (%d years old)\n", i + 1, list[i].name, list[i].age);
    }
}

// Function to add a person to the list
void add_person(person *list, char *name, int age) {
    int i;
    for (i = 0; i < MAX_NAME_LEN; i++) {
        if (list[i].name[i] == '\0') {
            break;
        }
    }
    if (i == MAX_NAME_LEN) {
        printf("Error: List is full, cannot add more people\n");
        return;
    }
    strcpy(list[i].name, name);
    list[i].age = age;
    i++;
}

// Function to remove a person from the list
void remove_person(person *list, int index) {
    int i;
    for (i = index; i < MAX_NAME_LEN - 1; i++) {
        list[i] = list[i + 1];
    }
    list[MAX_NAME_LEN - 1].name[0] = '\0';
}

// Function to check if a person is in the list
int contains(person *list, char *name) {
    int i;
    for (i = 0; i < MAX_NAME_LEN; i++) {
        if (strcmp(list[i].name, name) == 0) {
            return 1;
        }
    }
    return 0;
}

int main() {
    person list[MAX_NAME_LEN] = {0};
    int len = 0;

    // Add some people to the list
    add_person(&list, "Alice", 25);
    add_person(&list, "Bob", 30);
    add_person(&list, "Charlie", 35);

    // Print the list
    print_list(list, len);

    // Remove a person from the list
    remove_person(&list, 1);

    // Print the updated list
    print_list(list, len);

    // Check if a person is in the list
    if (contains(list, "Alice")) {
        printf("Alice is in the list\n");
    } else {
        printf("Alice is not in the list\n");
    }

    return 0;
}