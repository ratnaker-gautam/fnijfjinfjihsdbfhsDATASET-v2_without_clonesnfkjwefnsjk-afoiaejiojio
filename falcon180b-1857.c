//Falcon-180B DATASET v1.0 Category: Password management ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void generate_password(char *password, int length) {
    char charset[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int charset_size = strlen(charset);
    for (int i = 0; i < length; i++) {
        password[i] = charset[rand() % charset_size];
    }
    password[length] = '\0';
}

int main() {
    int choice;
    while (1) {
        printf("1. Generate password\n");
        printf("2. Save password\n");
        printf("3. View saved passwords\n");
        printf("4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
            case 1:
                char password[MAX_PASSWORD_LENGTH];
                int length;
                printf("Enter password length (1-100): ");
                scanf("%d", &length);
                if (length < 1 || length > 100) {
                    printf("Invalid password length.\n");
                    break;
                }
                generate_password(password, length);
                printf("Generated password: %s\n", password);
                break;
            case 2:
                printf("Enter password to save: ");
                scanf("%s", passwords[num_passwords].password);
                passwords[num_passwords].length = strlen(passwords[num_passwords].password);
                num_passwords++;
                break;
            case 3:
                if (num_passwords == 0) {
                    printf("No saved passwords.\n");
                } else {
                    printf("Saved passwords:\n");
                    for (int i = 0; i < num_passwords; i++) {
                        printf("%d. %s\n", i+1, passwords[i].password);
                    }
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }
    return 0;
}