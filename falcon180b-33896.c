//Falcon-180B DATASET v1.0 Category: Password management ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PASSWORDS 100
#define MAX_PASSWORD_LENGTH 50

typedef struct {
    char service[50];
    char username[50];
    char password[MAX_PASSWORD_LENGTH];
} Password;

int main() {
    int num_passwords = 0;
    Password passwords[MAX_PASSWORDS];
    char service[50];
    char username[50];
    char password[MAX_PASSWORD_LENGTH];
    int i;

    //initialize passwords array
    for(i=0;i<MAX_PASSWORDS;i++) {
        passwords[i].service[0] = '\0';
        passwords[i].username[0] = '\0';
        passwords[i].password[0] = '\0';
    }

    //input service, username, and password
    printf("Enter service: ");
    scanf("%s", service);
    printf("Enter username: ");
    scanf("%s", username);
    printf("Enter password: ");
    scanf("%s", password);

    //search for service in passwords array
    for(i=0;i<MAX_PASSWORDS;i++) {
        if(passwords[i].service[0] == '\0') {
            //empty slot found, add new password
            strcpy(passwords[i].service, service);
            strcpy(passwords[i].username, username);
            strcpy(passwords[i].password, password);
            num_passwords++;
            break;
        }
        else if(strcmp(passwords[i].service, service) == 0) {
            //service found, update password
            strcpy(passwords[i].password, password);
            break;
        }
    }

    //display passwords
    printf("\nPasswords:\n");
    for(i=0;i<num_passwords;i++) {
        printf("%s\t%s\t%s\n", passwords[i].service, passwords[i].username, passwords[i].password);
    }

    return 0;
}