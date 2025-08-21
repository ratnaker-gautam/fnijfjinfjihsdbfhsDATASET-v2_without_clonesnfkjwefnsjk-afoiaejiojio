//Falcon-180B DATASET v1.0 Category: Password management ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 100

typedef struct {
    char* username;
    char* password;
    bool is_favorite;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char* username, char* password, bool is_favorite) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: Maximum number of passwords reached.\n");
        return;
    }

    passwords[num_passwords].username = strdup(username);
    passwords[num_passwords].password = strdup(password);
    passwords[num_passwords].is_favorite = is_favorite;

    num_passwords++;
}

void remove_password(int index) {
    if (index < 0 || index >= num_passwords) {
        printf("Error: Invalid password index.\n");
        return;
    }

    free(passwords[index].username);
    free(passwords[index].password);

    for (int i = index; i < num_passwords - 1; i++) {
        passwords[i] = passwords[i + 1];
    }

    num_passwords--;
}

void print_passwords() {
    printf("Username\tPassword\tIs Favorite\n");
    for (int i = 0; i < num_passwords; i++) {
        printf("%s\t%s\t%s\n", passwords[i].username, passwords[i].password, passwords[i].is_favorite? "Yes" : "No");
    }
}

void save_passwords(char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: Could not save passwords.\n");
        return;
    }

    for (int i = 0; i < num_passwords; i++) {
        fprintf(file, "%s\t%s\t%s\n", passwords[i].username, passwords[i].password, passwords[i].is_favorite? "Yes" : "No");
    }

    fclose(file);
}

void load_passwords(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Could not load passwords.\n");
        return;
    }

    char line[MAX_PASSWORD_LENGTH];
    while (fgets(line, MAX_PASSWORD_LENGTH, file)!= NULL) {
        char* username = strtok(line, "\t");
        char* password = strtok(NULL, "\t");
        bool is_favorite = strcmp(strtok(NULL, "\t"), "Yes") == 0;

        add_password(username, password, is_favorite);
    }

    fclose(file);
}

int main() {
    add_password("example@example.com", "password123", true);
    add_password("test@test.com", "testpassword", false);

    print_passwords();

    save_passwords("passwords.txt");

    load_passwords("passwords.txt");

    print_passwords();

    return 0;
}