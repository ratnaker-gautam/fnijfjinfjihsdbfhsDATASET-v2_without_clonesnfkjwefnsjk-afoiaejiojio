//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: detailed
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>

#define MAX_PASSWORDS 10
#define MAX_LENGTH 20

// Structure to store password information
struct password {
    char *name;
    char *password;
    int age;
};

// Function to prompt user for password information
void get_password(struct password *passwords) {
    int i;

    for (i = 0; i < MAX_PASSWORDS; i++) {
        printf("Enter password for user %s: ", passwords[i].name);
        scanf("%19s", passwords[i].password);
        printf("Enter age of password (1-10): ");
        scanf("%d", &passwords[i].age);
    }
}

// Function to check if a password is valid
bool is_password_valid(struct password *passwords, int index) {
    int age = passwords[index].age;
    int current_time = time(NULL);

    if (current_time - passwords[index].age > 0 && current_time - passwords[index].age < 10) {
        return true;
    } else {
        return false;
    }
}

// Function to display the list of passwords
void display_passwords(struct password *passwords) {
    int i;

    for (i = 0; i < MAX_PASSWORDS; i++) {
        printf("%s (%d years old)\n", passwords[i].password, passwords[i].age);
    }
}

int main() {
    struct password passwords[MAX_PASSWORDS];

    // Initialize passwords
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = "Default User";
        passwords[i].password = "password123";
        passwords[i].age = 1;
    }

    // Prompt user for password information
    get_password(passwords);

    // Check if any passwords are valid
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        if (is_password_valid(passwords, i)) {
            printf("Password %d is valid\n", i + 1);
        } else {
            printf("Password %d is expired\n", i + 1);
        }
    }

    // Display the list of passwords
    display_passwords(passwords);

    return 0;
}