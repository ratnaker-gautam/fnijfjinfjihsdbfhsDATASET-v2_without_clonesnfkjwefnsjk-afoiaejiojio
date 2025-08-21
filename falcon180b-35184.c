//Falcon-180B DATASET v1.0 Category: Password management ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    time_t creation_time;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void generate_password(char* password, int length) {
    const char valid_chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_-+=}{][:;?><,./";
    int i;
    for (i = 0; i < length; i++) {
        password[i] = valid_chars[rand() % (sizeof(valid_chars) - 1)];
    }
    password[length] = '\0';
}

int main() {
    srand(time(NULL));
    int choice;
    do {
        printf("1. Generate password\n");
        printf("2. Store password\n");
        printf("3. Retrieve password\n");
        printf("4. Delete password\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char password[MAX_PASSWORD_LENGTH];
                int length;
                printf("Enter password length (between 8 and 50): ");
                scanf("%d", &length);
                if (length < 8 || length > 50) {
                    printf("Invalid password length.\n");
                } else {
                    generate_password(password, length);
                    printf("Generated password: %s\n", password);
                }
                break;
            case 2:
                char input_password[MAX_PASSWORD_LENGTH];
                printf("Enter password to store: ");
                scanf("%s", input_password);
                int found = 0;
                int i;
                for (i = 0; i < num_passwords; i++) {
                    if (strcmp(input_password, passwords[i].password) == 0) {
                        found = 1;
                        break;
                    }
                }
                if (!found) {
                    strcpy(passwords[num_passwords].password, input_password);
                    passwords[num_passwords].creation_time = time(NULL);
                    num_passwords++;
                    printf("Password stored successfully.\n");
                } else {
                    printf("Password already exists.\n");
                }
                break;
            case 3:
                if (num_passwords == 0) {
                    printf("No passwords found.\n");
                } else {
                    int i;
                    for (i = 0; i < num_passwords; i++) {
                        printf("%s - %ld\n", passwords[i].password, passwords[i].creation_time);
                    }
                }
                break;
            case 4:
                char delete_password[MAX_PASSWORD_LENGTH];
                printf("Enter password to delete: ");
                scanf("%s", delete_password);
                int deleted = 0;
                for (int i = 0; i < num_passwords; i++) {
                    if (strcmp(delete_password, passwords[i].password) == 0) {
                        memset(&passwords[i], 0, sizeof(Password));
                        deleted = 1;
                        break;
                    }
                }
                if (deleted) {
                    printf("Password deleted successfully.\n");
                } else {
                    printf("Password not found.\n");
                }
                break;
            case 5:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 5);
    return 0;
}