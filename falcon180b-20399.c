//Falcon-180B DATASET v1.0 Category: Password management ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char name[MAX_PASSWORD_LENGTH];
    char password[MAX_PASSWORD_LENGTH];
    time_t last_updated;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char *name, char *password) {
    if (num_passwords >= MAX_PASSWORDS) {
        printf("Error: maximum number of passwords reached.\n");
        return;
    }
    strcpy(passwords[num_passwords].name, name);
    strcpy(passwords[num_passwords].password, password);
    passwords[num_passwords].last_updated = time(NULL);
    num_passwords++;
}

void update_password(int index, char *password) {
    if (index >= num_passwords || index < 0) {
        printf("Error: invalid password index.\n");
        return;
    }
    strcpy(passwords[index].password, password);
    passwords[index].last_updated = time(NULL);
}

void delete_password(int index) {
    if (index >= num_passwords || index < 0) {
        printf("Error: invalid password index.\n");
        return;
    }
    for (int i = index; i < num_passwords - 1; i++) {
        strcpy(passwords[i].name, passwords[i+1].name);
        strcpy(passwords[i].password, passwords[i+1].password);
        passwords[i].last_updated = passwords[i+1].last_updated;
    }
    num_passwords--;
}

void list_passwords() {
    for (int i = 0; i < num_passwords; i++) {
        printf("%s: %s (last updated: %s)\n", passwords[i].name, passwords[i].password, ctime(&passwords[i].last_updated));
    }
}

void save_passwords(char *filename) {
    FILE *file = fopen(filename, "w");
    if (file == NULL) {
        printf("Error: could not save passwords to file.\n");
        return;
    }
    for (int i = 0; i < num_passwords; i++) {
        fprintf(file, "%s:%s:%s\n", passwords[i].name, passwords[i].password, ctime(&passwords[i].last_updated));
    }
    fclose(file);
}

void load_passwords(char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: could not load passwords from file.\n");
        return;
    }
    char line[1024];
    while (fgets(line, sizeof(line), file)!= NULL) {
        char *name = strtok(line, ":");
        char *password = strtok(NULL, ":");
        time_t last_updated = strtol(strtok(NULL, ":"), NULL, 10);
        add_password(name, password);
        passwords[num_passwords - 1].last_updated = last_updated;
    }
    fclose(file);
}

int main() {
    add_password("example.com", "password123");
    update_password(0, "newpassword456");
    delete_password(0);
    list_passwords();
    save_passwords("passwords.txt");
    load_passwords("passwords.txt");
    list_passwords();
    return 0;
}