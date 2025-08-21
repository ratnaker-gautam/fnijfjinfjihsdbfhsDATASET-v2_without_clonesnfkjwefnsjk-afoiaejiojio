//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_USERS 100
#define MAX_NAME_LENGTH 50
#define FILE_NAME "users.txt"

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} User;

void handleError(const char* message) {
    perror(message);
    exit(EXIT_FAILURE);
}

void readUsers(User* users, int* userCount) {
    FILE* file = fopen(FILE_NAME, "r");
    if (file == NULL) {
        handleError("Failed to open the file for reading");
    }

    *userCount = 0;
    while (fscanf(file, "%49s %d", users[*userCount].name, &users[*userCount].age) != EOF) {
        (*userCount)++;
        if (*userCount >= MAX_USERS) {
            printf("Maximum user limit reached, stopping reading from file.\n");
            break;
        }
    }

    if (fclose(file) != 0) {
        handleError("Failed to close the file after reading");
    }
}

void writeUser(const User* user) {
    FILE* file = fopen(FILE_NAME, "a");
    if (file == NULL) {
        handleError("Failed to open the file for writing");
    }

    if (fprintf(file, "%s %d\n", user->name, user->age) < 0) {
        handleError("Failed to write user data to file");
    }

    if (fclose(file) != 0) {
        handleError("Failed to close the file after writing");
    }
}

void printUsers(const User* users, int userCount) {
    printf("List of Users:\n");
    for (int i = 0; i < userCount; i++) {
        printf("Name: %s, Age: %d\n", users[i].name, users[i].age);
    }
}

void deleteUser(const char* name, User* users, int* userCount) {
    int found = 0;
    for (int i = 0; i < *userCount; i++) {
        if (strcmp(users[i].name, name) == 0) {
            found = 1;
            // Shift users left
            for (int j = i; j < *userCount - 1; j++) {
                users[j] = users[j + 1];
            }
            (*userCount)--;
            printf("User %s deleted successfully!\n", name);
            break;
        }
    }
    if (!found) {
        printf("User %s not found!\n", name);
    }
}

void displayMenu() {
    printf("\nUser Management System\n");
    printf("1. Add User\n");
    printf("2. List Users\n");
    printf("3. Delete User\n");
    printf("4. Exit\n");
    printf("Choose an option: ");
}

int main() {
    User users[MAX_USERS];
    int userCount = 0;
    int choice;

    readUsers(users, &userCount);

    while (1) {
        displayMenu();
        if (scanf("%d", &choice) != 1) {
            printf("Invalid input! Please enter a number.\n");
            while(getchar() != '\n'); // clear invalid input
            continue;
        }

        switch (choice) {
            case 1: {
                User newUser;
                printf("Enter name: ");
                scanf("%49s", newUser.name);
                printf("Enter age: ");
                scanf("%d", &newUser.age);
                writeUser(&newUser);
                printf("User %s added successfully!\n", newUser.name);
                break;
            }
            case 2:
                printUsers(users, userCount);
                break;
            case 3: {
                char name[MAX_NAME_LENGTH];
                printf("Enter name of the user to delete: ");
                scanf("%49s", name);
                deleteUser(name, users, &userCount);
                break;
            }
            case 4:
                printf("Exiting the program...\n");
                return 0;
            default:
                printf("Invalid option. Please try again.\n");
        }
    }

    return 0;
}