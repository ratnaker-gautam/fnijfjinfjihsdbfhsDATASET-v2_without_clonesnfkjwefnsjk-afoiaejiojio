//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_RECORDS 1000
#define MAX_NAME_LEN 50
#define MAX_EMAIL_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char email[MAX_EMAIL_LEN];
    int age;
} User;

void loadData(User users[], int *count);
void saveData(const User users[], int count);
void displayAllUsers(const User users[], int count);
void filterByAge(const User users[], int count, int minAge, int maxAge);
void searchByEmail(const User users[], int count, const char *email);
void addUser(User users[], int *count);
void deleteUserByEmail(User users[], int *count, const char *email);

int main() {
    User users[MAX_RECORDS];
    int userCount = 0;
    int choice;

    loadData(users, &userCount);

    while (1) {
        printf("\n--- User Data Mining Menu ---\n");
        printf("1. Display All Users\n");
        printf("2. Filter Users by Age\n");
        printf("3. Search User by Email\n");
        printf("4. Add New User\n");
        printf("5. Delete User by Email\n");
        printf("6. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        getchar();  // Clear newline character from the buffer

        switch (choice) {
            case 1:
                displayAllUsers(users, userCount);
                break;
            case 2: {
                int minAge, maxAge;
                printf("Enter minimum age: ");
                scanf("%d", &minAge);
                printf("Enter maximum age: ");
                scanf("%d", &maxAge);
                filterByAge(users, userCount, minAge, maxAge);
                break;
            }
            case 3: {
                char email[MAX_EMAIL_LEN];
                printf("Enter email to search: ");
                fgets(email, MAX_EMAIL_LEN, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character from input
                searchByEmail(users, userCount, email);
                break;
            }
            case 4:
                addUser(users, &userCount);
                saveData(users, userCount);
                break;
            case 5: {
                char email[MAX_EMAIL_LEN];
                printf("Enter email to delete: ");
                fgets(email, MAX_EMAIL_LEN, stdin);
                email[strcspn(email, "\n")] = 0; // Remove newline character from input
                deleteUserByEmail(users, &userCount, email);
                saveData(users, userCount);
                break;
            }
            case 6:
                saveData(users, userCount);
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}

void loadData(User users[], int *count) {
    FILE *file = fopen("users.txt", "r");
    if (!file) {
        perror("Failed to open users.txt");
        return;
    }
    while (fscanf(file, "%49[^,],%99[^,],%d\n", users[*count].name, users[*count].email, &users[*count].age) == 3) {
        (*count)++;
    }
    fclose(file);
}

void saveData(const User users[], int count) {
    FILE *file = fopen("users.txt", "w");
    if (!file) {
        perror("Failed to open users.txt for writing");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s,%d\n", users[i].name, users[i].email, users[i].age);
    }
    fclose(file);
}

void displayAllUsers(const User users[], int count) {
    printf("\n--- All Users ---\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, Email: %s, Age: %d\n", users[i].name, users[i].email, users[i].age);
    }
}

void filterByAge(const User users[], int count, int minAge, int maxAge) {
    printf("\n--- Users between ages %d and %d ---\n", minAge, maxAge);
    for (int i = 0; i < count; i++) {
        if (users[i].age >= minAge && users[i].age <= maxAge) {
            printf("Name: %s, Email: %s, Age: %d\n", users[i].name, users[i].email, users[i].age);
        }
    }
}

void searchByEmail(const User users[], int count, const char *email) {
    printf("\n--- Searching for Email: %s ---\n", email);
    for (int i = 0; i < count; i++) {
        if (strcmp(users[i].email, email) == 0) {
            printf("Found User - Name: %s, Age: %d\n", users[i].name, users[i].age);
            return;
        }
    }
    printf("No user found with email: %s\n", email);
}

void addUser(User users[], int *count) {
    if (*count >= MAX_RECORDS) {
        printf("Maximum number of users reached!\n");
        return;
    }
    printf("Enter Name: ");
    fgets(users[*count].name, MAX_NAME_LEN, stdin);
    users[*count].name[strcspn(users[*count].name, "\n")] = 0; // Remove newline
    printf("Enter Email: ");
    fgets(users[*count].email, MAX_EMAIL_LEN, stdin);
    users[*count].email[strcspn(users[*count].email, "\n")] = 0; // Remove newline
    printf("Enter Age: ");
    scanf("%d", &users[*count].age);
    getchar();  // Clear newline character from the buffer
    (*count)++;
    printf("User added successfully!\n");
}

void deleteUserByEmail(User users[], int *count, const char *email) {
    for (int i = 0; i < *count; i++) {
        if (strcmp(users[i].email, email) == 0) {
            // Shift remaining users left
            for (int j = i; j < *count - 1; j++) {
                users[j] = users[j + 1];
            }
            (*count)--;
            printf("User with email %s deleted successfully!\n", email);
            return;
        }
    }
    printf("No user found with email: %s\n", email);
}