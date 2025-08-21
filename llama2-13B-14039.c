//LLAMA2-13B DATASET v1.0 Category: Password management ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define MAX_PASSWORDS 10
#define MAX_LENGTH 20
#define MIN_LENGTH 8

struct password {
    char *name;
    char *password;
    int created;
    int last_used;
};

int main() {
    struct password passwords[MAX_PASSWORDS];
    int i, j;
    char *new_password;
    char *old_password;
    int choice;

    // Initialize passwords
    for (i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].name = "User";
        passwords[i].password = "password123";
        passwords[i].created = time(NULL);
        passwords[i].last_used = 0;
    }

    do {
        // Print menu
        printf("Password Management Menu\n");
        printf("1. Add New Password\n");
        printf("2. Modify Existing Password\n");
        printf("3. Remove Password\n");
        printf("4. List All Passwords\n");
        printf("5. Quit\n");

        // Get user input
        scanf("%d", &choice);

        // Handle user input
        switch (choice) {
            case 1:
                // Add new password
                printf("Enter new password: ");
                fgets(new_password, MAX_LENGTH, stdin);
                for (j = 0; new_password[j] != '\0'; j++) {
                    if (isalpha(new_password[j]) || isdigit(new_password[j])) {
                        passwords[i].password = new_password;
                        passwords[i].created = time(NULL);
                        passwords[i].last_used = 0;
                        break;
                    }
                }
                printf("New password added\n");
                break;

            case 2:
                // Modify existing password
                printf("Enter password to modify: ");
                fgets(old_password, MAX_LENGTH, stdin);
                for (j = 0; old_password[j] != '\0'; j++) {
                    if (isalpha(old_password[j]) || isdigit(old_password[j])) {
                        for (i = 0; i < MAX_PASSWORDS; i++) {
                            if (strcmp(passwords[i].password, old_password) == 0) {
                                passwords[i].password = new_password;
                                passwords[i].created = time(NULL);
                                passwords[i].last_used = 0;
                                break;
                            }
                        }
                        printf("Password modified\n");
                        break;
                    }
                }
                break;

            case 3:
                // Remove password
                printf("Enter password to remove: ");
                fgets(old_password, MAX_LENGTH, stdin);
                for (j = 0; old_password[j] != '\0'; j++) {
                    if (isalpha(old_password[j]) || isdigit(old_password[j])) {
                        for (i = 0; i < MAX_PASSWORDS; i++) {
                            if (strcmp(passwords[i].password, old_password) == 0) {
                                passwords[i].password = NULL;
                                break;
                            }
                        }
                        printf("Password removed\n");
                        break;
                    }
                }
                break;

            case 4:
                // List all passwords
                printf("List of Passwords:\n");
                for (i = 0; i < MAX_PASSWORDS; i++) {
                    if (passwords[i].password != NULL) {
                        printf("%d. %s (%d/%d)\n", i + 1, passwords[i].name, passwords[i].last_used, passwords[i].created);
                    }
                }
                break;

            case 5:
                // Quit
                printf("Goodbye!)\n");
                return 0;
                break;

            default:
                printf("Invalid input. Please try again.\n");
                break;
        }
    } while (1);

    return 0;
}