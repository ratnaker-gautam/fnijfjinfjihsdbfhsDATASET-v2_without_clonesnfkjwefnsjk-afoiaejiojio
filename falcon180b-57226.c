//Falcon-180B DATASET v1.0 Category: Password management ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 1000 // maximum number of passwords that can be stored
#define MAX_PASSWORD_LENGTH 50 // maximum length of a password
#define MAX_USERNAME_LENGTH 20 // maximum length of a username

typedef struct {
    char username[MAX_USERNAME_LENGTH]; // username for the password
    char password[MAX_PASSWORD_LENGTH]; // password
    time_t creation_time; // time when the password was created
} Password;

Password passwords[MAX_PASSWORDS]; // array to store passwords
int num_passwords = 0; // number of passwords in the array

void generate_password(char* password, int length) {
    const char chars[] = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789!@#$%^&*()_+";
    for (int i = 0; i < length; i++) {
        password[i] = chars[rand() % strlen(chars)];
    }
    password[length] = '\0';
}

int main() {
    srand(time(NULL));

    // initialize the array of passwords
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        passwords[i].username[0] = '\0';
        passwords[i].password[0] = '\0';
        passwords[i].creation_time = 0;
    }

    int choice;
    do {
        printf("Password Manager\n");
        printf("1. Add password\n");
        printf("2. View passwords\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter username: ");
            scanf("%s", passwords[num_passwords].username);
            generate_password(passwords[num_passwords].password, rand() % MAX_PASSWORD_LENGTH + 8); // generate a random password with a length between 8 and MAX_PASSWORD_LENGTH
            passwords[num_passwords].creation_time = time(NULL);
            num_passwords++;
            break;
        case 2:
            printf("Passwords:\n");
            for (int i = 0; i < num_passwords; i++) {
                printf("%s - %s\n", passwords[i].username, passwords[i].password);
            }
            break;
        case 3:
            printf("Exiting program...\n");
            break;
        default:
            printf("Invalid choice!\n");
        }
    } while (choice!= 3);

    return 0;
}