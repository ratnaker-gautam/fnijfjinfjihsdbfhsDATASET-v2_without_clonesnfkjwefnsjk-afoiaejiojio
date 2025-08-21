//Falcon-180B DATASET v1.0 Category: Password management ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PASSWORDS 100
#define PASSWORD_LEN 32
#define MIN_LEN 8

typedef struct {
    char password[PASSWORD_LEN];
    time_t timestamp;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void generate_password(char* password) {
    int len = rand() % (PASSWORD_LEN - MIN_LEN + 1) + MIN_LEN;
    for (int i = 0; i < len; i++) {
        password[i] = rand() % 26 + 'a';
    }
    password[len] = '\0';
}

int compare_passwords(const void* a, const void* b) {
    return strcmp(*(char**)a, *(char**)b);
}

void save_passwords() {
    FILE* file = fopen("passwords.txt", "w");
    if (file == NULL) {
        printf("Error saving passwords.\n");
        return;
    }
    for (int i = 0; i < num_passwords; i++) {
        fprintf(file, "%s\n", passwords[i].password);
    }
    fclose(file);
}

void load_passwords() {
    FILE* file = fopen("passwords.txt", "r");
    if (file == NULL) {
        printf("No saved passwords found.\n");
        return;
    }
    char password[PASSWORD_LEN];
    while (fscanf(file, "%s", password)!= EOF) {
        Password p;
        strcpy(p.password, password);
        p.timestamp = time(NULL);
        passwords[num_passwords++] = p;
    }
    fclose(file);
}

int main() {
    srand(time(NULL));
    load_passwords();

    int choice;
    do {
        printf("\nPassword Manager\n");
        printf("1. Generate new password\n");
        printf("2. Save passwords\n");
        printf("3. Load passwords\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char password[PASSWORD_LEN];
                generate_password(password);
                printf("Generated password: %s\n", password);
                break;
            case 2:
                save_passwords();
                printf("Passwords saved.\n");
                break;
            case 3:
                load_passwords();
                printf("Passwords loaded.\n");
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice!= 4);

    return 0;
}