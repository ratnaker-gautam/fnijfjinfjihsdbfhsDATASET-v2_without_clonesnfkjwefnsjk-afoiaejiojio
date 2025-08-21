//Falcon-180B DATASET v1.0 Category: Password management ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char username[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
} Password;

Password passwords[MAX_PASSWORDS];
int numPasswords = 0;

void generatePassword(char *username, char *password) {
    int length = rand() % MAX_PASSWORD_LENGTH + 1;
    char *chars = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789!@#$%^&*()_+";
    for (int i = 0; i < length; i++) {
        password[i] = chars[rand() % strlen(chars)];
    }
    strcpy(passwords[numPasswords].username, username);
    strcpy(passwords[numPasswords].password, password);
    numPasswords++;
}

void printPasswords() {
    printf("Username\t\tPassword\n");
    for (int i = 0; i < numPasswords; i++) {
        printf("%s\t\t%s\n", passwords[i].username, passwords[i].password);
    }
}

void savePasswords(char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        return;
    }
    for (int i = 0; i < numPasswords; i++) {
        fprintf(file, "%s\t\t%s\n", passwords[i].username, passwords[i].password);
    }
    fclose(file);
}

void loadPasswords(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not open file %s\n", filename);
        return;
    }
    char line[MAX_PASSWORD_LENGTH];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *username = strtok(line, "\t");
        char *password = strtok(NULL, "\n");
        strcpy(passwords[numPasswords].username, username);
        strcpy(passwords[numPasswords].password, password);
        numPasswords++;
    }
    fclose(file);
}

int main() {
    srand(time(NULL));
    generatePassword("example", "password");
    printPasswords();
    savePasswords("passwords.txt");
    loadPasswords("passwords.txt");
    printPasswords();
    return 0;
}