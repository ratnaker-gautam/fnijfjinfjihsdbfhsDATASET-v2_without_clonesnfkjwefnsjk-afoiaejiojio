//Falcon-180B DATASET v1.0 Category: Password management ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char password[MAX_PASSWORD_LENGTH];
    bool used;
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void generate_password(char* password, int length) {
    const char alphanum[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
    for (int i = 0; i < length; i++) {
        password[i] = alphanum[rand() % strlen(alphanum)];
    }
    password[length] = '\0';
}

int main() {
    srand(time(NULL));
    int choice;
    while (1) {
        printf("\nPassword Manager\n");
        printf("1. Generate a new password\n");
        printf("2. Store a password\n");
        printf("3. Retrieve a password\n");
        printf("4. Exit\n");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            char password[MAX_PASSWORD_LENGTH];
            int length;
            printf("Enter password length (max %d): ", MAX_PASSWORD_LENGTH);
            scanf("%d", &length);
            generate_password(password, length);
            printf("Generated password: %s\n", password);
            break;
        case 2:
            printf("Enter password: ");
            scanf("%s", passwords[num_passwords].password);
            passwords[num_passwords].used = true;
            num_passwords++;
            break;
        case 3:
            printf("Enter password index: ");
            int index;
            scanf("%d", &index);
            if (index >= 0 && index < num_passwords && passwords[index].used) {
                printf("Password: %s\n", passwords[index].password);
            } else {
                printf("Invalid password index\n");
            }
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }
    return 0;
}