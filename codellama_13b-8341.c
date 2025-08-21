//Code Llama-13B DATASET v1.0 Category: Database simulation ; Style: romantic
/*
 * A romantic database simulation program
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 256
#define MAX_EMAIL_LENGTH 128
#define MAX_PHONE_LENGTH 32

struct person {
    char name[MAX_NAME_LENGTH];
    char email[MAX_EMAIL_LENGTH];
    char phone[MAX_PHONE_LENGTH];
};

struct person database[1000];

int main() {
    // Initialize the database
    for (int i = 0; i < 1000; i++) {
        strcpy(database[i].name, "");
        strcpy(database[i].email, "");
        strcpy(database[i].phone, "");
    }

    // Simulate user input
    for (int i = 0; i < 100; i++) {
        char name[MAX_NAME_LENGTH];
        char email[MAX_EMAIL_LENGTH];
        char phone[MAX_PHONE_LENGTH];

        printf("Enter name: ");
        scanf("%s", name);
        printf("Enter email: ");
        scanf("%s", email);
        printf("Enter phone: ");
        scanf("%s", phone);

        int index = rand() % 1000;
        strcpy(database[index].name, name);
        strcpy(database[index].email, email);
        strcpy(database[index].phone, phone);
    }

    // Simulate search
    for (int i = 0; i < 100; i++) {
        char search_name[MAX_NAME_LENGTH];
        printf("Enter name to search: ");
        scanf("%s", search_name);

        for (int j = 0; j < 1000; j++) {
            if (strcmp(database[j].name, search_name) == 0) {
                printf("Name: %s\n", database[j].name);
                printf("Email: %s\n", database[j].email);
                printf("Phone: %s\n", database[j].phone);
                break;
            }
        }
    }

    return 0;
}