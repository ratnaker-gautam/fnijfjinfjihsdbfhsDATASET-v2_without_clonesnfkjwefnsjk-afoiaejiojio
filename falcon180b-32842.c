//Falcon-180B DATASET v1.0 Category: Password management ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50
#define MAX_USERNAME_LENGTH 50

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    int is_favorite;
} Password;

void generate_password(char* password, int length) {
    const char* characters = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    for (int i = 0; i < length; i++) {
        password[i] = characters[rand() % strlen(characters)];
    }
    password[length] = '\0';
}

int main() {
    srand(time(NULL));
    char username[MAX_USERNAME_LENGTH];
    printf("Enter your username: ");
    fgets(username, MAX_USERNAME_LENGTH, stdin);
    username[strcspn(username, "\n")] = '\0';

    int num_passwords = 0;
    Password passwords[MAX_PASSWORDS];
    while (num_passwords < MAX_PASSWORDS) {
        char website[MAX_USERNAME_LENGTH];
        printf("Enter the website or service: ");
        fgets(website, MAX_USERNAME_LENGTH, stdin);
        website[strcspn(website, "\n")] = '\0';

        char password[MAX_PASSWORD_LENGTH];
        int length = 8;
        while (length < MAX_PASSWORD_LENGTH && length < strlen(website)) {
            printf("Enter password length (minimum %d): ", length);
            scanf("%d", &length);
        }
        generate_password(password, length);

        strcpy(passwords[num_passwords].username, website);
        strcpy(passwords[num_passwords].password, password);
        passwords[num_passwords].is_favorite = 0;
        num_passwords++;

        char repeat;
        printf("Do you want to add another password? (y/n): ");
        scanf(" %c", &repeat);
        if (repeat!= 'y') {
            break;
        }
    }

    printf("\nPasswords:\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s - %s\n", passwords[i].username, passwords[i].password);
    }

    return 0;
}