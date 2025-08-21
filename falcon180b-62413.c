//Falcon-180B DATASET v1.0 Category: Password management ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 64
#define MAX_USERNAME_LENGTH 64
#define MAX_SALT_LENGTH 16

typedef struct {
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    char salt[MAX_SALT_LENGTH];
} password_t;

int main() {
    password_t passwords[MAX_PASSWORDS];
    int num_passwords = 0;
    char username[MAX_USERNAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    char salt[MAX_SALT_LENGTH];
    int i;

    // Initialize random seed
    srand(time(NULL));

    // Generate a random salt
    for (i = 0; i < MAX_SALT_LENGTH; i++) {
        salt[i] = rand() % 94 + 33; // Use printable ASCII characters
    }

    // Prompt user for username
    printf("Enter your username: ");
    scanf("%s", username);

    // Prompt user for password
    printf("Enter your password: ");
    scanf("%s", password);

    // Generate a salted hash of the password
    char *hashed_password = malloc(MAX_PASSWORD_LENGTH + 1);
    sprintf(hashed_password, "%s%s", password, salt);
    char *hash = malloc(MAX_PASSWORD_LENGTH + 1);
    char *salt_copy = malloc(MAX_SALT_LENGTH + 1);
    strcpy(salt_copy, salt);
    strcat(hash, salt_copy);
    strcat(hash, password);
    for (i = 0; i < strlen(hash); i++) {
        hash[i] = toupper(hash[i]);
    }
    strcpy(hashed_password, hash);
    free(hash);
    free(salt_copy);

    // Add the password to the list
    passwords[num_passwords].username[0] = '\0';
    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, hashed_password);
    strcpy(passwords[num_passwords].salt, salt);
    num_passwords++;

    // Save the passwords to a file
    FILE *passwords_file = fopen("passwords.txt", "w");
    if (passwords_file == NULL) {
        printf("Error: could not open passwords file.\n");
        exit(1);
    }
    for (i = 0; i < num_passwords; i++) {
        fprintf(passwords_file, "Username: %s\nPassword: %s\n", passwords[i].username, passwords[i].password);
    }
    fclose(passwords_file);

    return 0;
}