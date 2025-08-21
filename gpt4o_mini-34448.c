//GPT-4o-mini DATASET v1.0 Category: User Input Sanitizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_INPUT_LENGTH 256
#define MAX_USERS 10

typedef struct {
    char username[MAX_INPUT_LENGTH];
    char email[MAX_INPUT_LENGTH];
} User;

void sanitize_input(char *input) {
    char *ptr = input;
    while (*ptr) {
        if (isspace(*ptr) || isalnum(*ptr) || strchr("._-@", *ptr)) {
            ptr++;
        } else {
            *ptr = '\0'; // Terminate string on invalid character
            break;
        }
    }
}

void get_user_input(User *user) {
    printf("Enter username: ");
    fgets(user->username, sizeof(user->username), stdin);
    sanitize_input(user->username);
    
    printf("Enter email: ");
    fgets(user->email, sizeof(user->email), stdin);
    sanitize_input(user->email);
}

void display_user(const User *user) {
    printf("Username: %s\n", user->username);
    printf("Email: %s\n", user->email);
}

void save_users(User users[], int count) {
    FILE *file = fopen("users.txt", "w");
    if (!file) {
        perror("Unable to open file");
        exit(EXIT_FAILURE);
    }
    
    for (int i = 0; i < count; i++) {
        fprintf(file, "%s,%s\n", users[i].username, users[i].email);
    }

    fclose(file);
    printf("Users saved to file.\n");
}

void load_users(User users[], int *count) {
    FILE *file = fopen("users.txt", "r");
    if (!file) {
        perror("Unable to open file");
        return;
    }

    char line[MAX_INPUT_LENGTH * 2];
    while (fgets(line, sizeof(line), file) && *count < MAX_USERS) {
        char *token = strtok(line, ",");
        if (token) {
            strncpy(users[*count].username, token, MAX_INPUT_LENGTH);
            token = strtok(NULL, ",");
            if (token) {
                strncpy(users[*count].email, token, MAX_INPUT_LENGTH);
                (*count)++;
            }
        }
    }
    
    fclose(file);
    printf("%d users loaded from file.\n", *count);
}

void remove_trailing_newline(char *str) {
    size_t len = strlen(str);
    if (len > 0 && str[len - 1] == '\n') {
        str[len - 1] = '\0';
    }
}

int main() {
    User users[MAX_USERS];
    int user_count = 0;
    char choice[MAX_INPUT_LENGTH];

    load_users(users, &user_count);

    while (1) {
        printf("Choose an action:\n");
        printf("1. Add User\n");
        printf("2. Display Users\n");
        printf("3. Save Users to File\n");
        printf("4. Exit\n");
        printf("Your choice: ");
        fgets(choice, sizeof(choice), stdin);
        remove_trailing_newline(choice);

        if (strcmp(choice, "1") == 0) {
            if (user_count < MAX_USERS) {
                get_user_input(&users[user_count]);
                user_count++;
            } else {
                printf("User limit reached! Cannot add more users.\n");
            }
        } else if (strcmp(choice, "2") == 0) {
            printf("User List:\n");
            for (int i = 0; i < user_count; i++) {
                display_user(&users[i]);
            }
        } else if (strcmp(choice, "3") == 0) {
            save_users(users, user_count);
        } else if (strcmp(choice, "4") == 0) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}