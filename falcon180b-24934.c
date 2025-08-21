//Falcon-180B DATASET v1.0 Category: Password management ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 1000
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    int length;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords;

void generate_password(Password *password) {
    int length = rand() % 8 + 8;
    password->length = length;
    for (int i = 0; i < length; i++) {
        password->password[i] = rand() % 26 + 'a';
    }
}

void save_passwords() {
    FILE *file;
    file = fopen("passwords.txt", "w");
    if (file == NULL) {
        printf("Error: could not save passwords.\n");
        exit(1);
    }
    for (int i = 0; i < num_passwords; i++) {
        fprintf(file, "%s\n", passwords[i].password);
    }
    fclose(file);
}

void load_passwords() {
    FILE *file;
    file = fopen("passwords.txt", "r");
    if (file == NULL) {
        printf("Error: could not load passwords.\n");
        exit(1);
    }
    char password[MAX_PASSWORD_LENGTH];
    while (fscanf(file, "%s", password)!= EOF) {
        int length = strlen(password);
        if (length > 0 && length <= MAX_PASSWORD_LENGTH) {
            Password *new_password = &passwords[num_passwords];
            new_password->length = length;
            strcpy(new_password->password, password);
            num_passwords++;
        }
    }
    fclose(file);
}

int main() {
    srand(time(NULL));
    num_passwords = 0;
    for (int i = 0; i < MAX_PASSWORDS; i++) {
        generate_password(&passwords[i]);
        num_passwords++;
    }
    save_passwords();
    return 0;
}