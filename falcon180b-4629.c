//Falcon-180B DATASET v1.0 Category: Password management ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_PASSWORDS 100

typedef struct {
    char username[50];
    char password[100];
} Password;

Password passwords[MAX_PASSWORDS];
int num_passwords = 0;

void add_password(char* username, char* password) {
    strcpy(passwords[num_passwords].username, username);
    strcpy(passwords[num_passwords].password, password);
    num_passwords++;
}

int find_password(char* username) {
    int i;
    for (i = 0; i < num_passwords; i++) {
        if (strcmp(passwords[i].username, username) == 0) {
            return i;
        }
    }
    return -1;
}

void print_passwords() {
    int i;
    for (i = 0; i < num_passwords; i++) {
        printf("%s:%s\n", passwords[i].username, passwords[i].password);
    }
}

int main() {
    char choice;
    do {
        printf("Password Manager\n");
        printf("1. Add Password\n");
        printf("2. Find Password\n");
        printf("3. Print Passwords\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch(choice) {
            case '1':
                char username[50], password[100];
                printf("Enter username: ");
                scanf("%s", username);
                printf("Enter password: ");
                scanf("%s", password);
                add_password(username, password);
                printf("Password added successfully!\n");
                break;
            case '2':
                char search_username[50];
                printf("Enter username to search: ");
                scanf("%s", search_username);
                int index = find_password(search_username);
                if (index!= -1) {
                    printf("Password found for %s\n", search_username);
                    printf("%s:%s\n", passwords[index].username, passwords[index].password);
                } else {
                    printf("Password not found for %s\n", search_username);
                }
                break;
            case '3':
                print_passwords();
                break;
            case '4':
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while(choice!= '4');
    return 0;
}