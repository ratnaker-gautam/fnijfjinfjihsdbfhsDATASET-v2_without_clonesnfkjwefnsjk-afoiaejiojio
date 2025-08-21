//Falcon-180B DATASET v1.0 Category: Mailing list manager ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>

#define MAX_LIST_SIZE 1000

// Struct to hold mailing list data
typedef struct {
    char name[50];
    char email[100];
} mailing_list;

// Function to add a new user to the mailing list
void add_user(mailing_list* list, int size, char* name, char* email) {
    if (size >= MAX_LIST_SIZE) {
        printf("Error: Mailing list is full!\n");
        return;
    }
    strcpy(list[size].name, name);
    strcpy(list[size].email, email);
    size++;
}

// Function to remove a user from the mailing list
void remove_user(mailing_list* list, int size, char* email) {
    int i;
    for (i = 0; i < size; i++) {
        if (strcmp(list[i].email, email) == 0) {
            strcpy(list[i].name, "");
            strcpy(list[i].email, "");
            size--;
            return;
        }
    }
    printf("Error: User not found in mailing list!\n");
}

// Function to print the mailing list
void print_list(mailing_list* list, int size) {
    int i;
    for (i = 0; i < size; i++) {
        printf("%s - %s\n", list[i].name, list[i].email);
    }
}

int main() {
    mailing_list list[MAX_LIST_SIZE];
    int size = 0;

    // Initialize mailing list
    strcpy(list[size].name, "John Doe");
    strcpy(list[size].email, "johndoe@example.com");
    size++;

    strcpy(list[size].name, "Jane Doe");
    strcpy(list[size].email, "janedoe@example.com");
    size++;

    // Print initial mailing list
    printf("Initial mailing list:\n");
    print_list(list, size);

    // Add a new user
    char name[50] = "New User";
    char email[100] = "newuser@example.com";
    add_user(list, size, name, email);

    // Print updated mailing list
    printf("\nMailing list after adding new user:\n");
    print_list(list, size);

    // Remove a user
    char remove_email[100] = "johndoe@example.com";
    remove_user(list, size, remove_email);

    // Print updated mailing list
    printf("\nMailing list after removing user:\n");
    print_list(list, size);

    return 0;
}