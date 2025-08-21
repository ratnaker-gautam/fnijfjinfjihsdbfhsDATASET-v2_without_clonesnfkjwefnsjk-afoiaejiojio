//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PASSWORD_LENGTH 20
#define MAX_USERS 10

// Structure to store user information
typedef struct {
    char name[50];
    char password[PASSWORD_LENGTH];
} user_info;

// Array to store user information
user_info users[MAX_USERS];

// Function to get user input for password and store it in the array
void get_password(int index) {
    printf("Enter password for user %d: ", index + 1);
    fgets(users[index].password, PASSWORD_LENGTH, stdin);
}

// Function to check if the input password matches the stored password
int check_password(int index) {
    return strcmp(users[index].password, users[index].password) == 0;
}

int main() {
    int i, j;

    // Initialize the array with random passwords
    for (i = 0; i < MAX_USERS; i++) {
        srand(time(NULL));
        for (j = 0; j < PASSWORD_LENGTH; j++) {
            users[i].password[j] = 'a' + (rand() % 26);
        }
    }

    // Print the initial password for each user
    for (i = 0; i < MAX_USERS; i++) {
        printf("%d: %s\n", i + 1, users[i].password);
    }

    // Ask the user to input a password for each user
    for (i = 0; i < MAX_USERS; i++) {
        get_password(i);
    }

    // Check if the input passwords match the stored passwords
    for (i = 0; i < MAX_USERS; i++) {
        if (!check_password(i)) {
            printf("Invalid password for user %d. Please try again.\n", i + 1);
        }
    }

    return 0;
}