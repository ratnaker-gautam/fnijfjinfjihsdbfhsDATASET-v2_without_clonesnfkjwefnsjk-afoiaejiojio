//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 10
#define MAX_ATTEMPTS 3

struct password {
    char *name;
    char *password;
    int attempts;
};

int main() {
    struct password passwords[MAX_PASSWORDS];
    int i, j;

    // Initialize passwords
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = "User";
        passwords[i].password = "password123";
        passwords[i].attempts = 0;
    }

    // Password management menu
    while (1) {
        printf("Password Management Menu\n");
        printf("1. Add New Password\n");
        printf("2. View Passwords\n");
        printf("3. Change Password\n");
        printf("4. Remove Password\n");
        printf("5. Quit\n");

        int choice = getchar() - '0';

        // Add new password
        if (choice == 1) {
            printf("Enter name: ");
            fgets(passwords[i].name, 50, stdin);
            printf("Enter password: ");
            fgets(passwords[i].password, 50, stdin);
            passwords[i].attempts = 0;
            i++;
        }

        // View passwords
        if (choice == 2) {
            for (i = 0; i < MAX_PASSWORDS; i++) {
                printf("%d. %s (%d attempts)\n", i + 1, passwords[i].name, passwords[i].attempts);
            }
        }

        // Change password
        if (choice == 3) {
            int correct = 0;
            for (i = 0; i < MAX_PASSWORDS; i++) {
                if (strcmp(passwords[i].password, "password123") == 0) {
                    correct++;
                }
            }
            if (correct > 0) {
                printf("Found %d correct passwords\n", correct);
            } else {
                printf("No correct passwords found\n");
            }
        }

        // Remove password
        if (choice == 4) {
            int remove = getchar() - '0';
            if (remove > 0 && remove <= MAX_PASSWORDS) {
                for (i = 0; i < MAX_PASSWORDS; i++) {
                    if (i == remove) {
                        passwords[i].name = "Deleted";
                        passwords[i].password = "deleted";
                        passwords[i].attempts = 0;
                    }
                }
            }
        }

        // Quit
        if (choice == 5) {
            break;
        }
    }

    // Print remaining passwords
    for (i = 0; i < MAX_PASSWORDS; i++) {
        printf("%d. %s (%d attempts)\n", i + 1, passwords[i].name, passwords[i].attempts);
    }

    return 0;
}