//Falcon-180B DATASET v1.0 Category: Password management ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 100
#define PASSWORD_LENGTH 20

typedef struct {
    char password[PASSWORD_LENGTH];
    time_t creation_time;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void generate_password(char* password) {
    char chars[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    int length = strlen(chars);
    for (int i = 0; i < PASSWORD_LENGTH; i++) {
        password[i] = chars[rand() % length];
    }
    password[PASSWORD_LENGTH - 1] = '\0';
}

int main() {
    srand(time(NULL));

    int choice;
    do {
        printf("Welcome to the surrealist password manager!\n");
        printf("Please choose an option:\n");
        printf("1. Generate a new password\n");
        printf("2. Store a password\n");
        printf("3. Retrieve a password\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char password[PASSWORD_LENGTH];
                generate_password(password);
                printf("Your new password is: %s\n", password);
                break;
            case 2:
                if (num_passwords >= MAX_PASSWORDS) {
                    printf("Sorry, you have reached the maximum number of passwords.\n");
                } else {
                    printf("Enter the password to store:\n");
                    scanf("%s", passwords[num_passwords].password);
                    passwords[num_passwords].creation_time = time(NULL);
                    num_passwords++;
                    printf("Password stored successfully!\n");
                }
                break;
            case 3:
                if (num_passwords == 0) {
                    printf("You have no stored passwords.\n");
                } else {
                    printf("Enter the index of the password to retrieve (0 to %d):\n", num_passwords - 1);
                    int index;
                    scanf("%d", &index);
                    if (index >= 0 && index < num_passwords) {
                        printf("Your password is: %s\n", passwords[index].password);
                    } else {
                        printf("Invalid index.\n");
                    }
                }
                break;
            case 4:
                printf("Goodbye!\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}