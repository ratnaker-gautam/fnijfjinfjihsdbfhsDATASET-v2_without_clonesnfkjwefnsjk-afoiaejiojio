//Falcon-180B DATASET v1.0 Category: Password management ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#define MAX_PASSWORDS 100
#define MIN_PASSWORD_LENGTH 8
#define MAX_PASSWORD_LENGTH 32

typedef struct {
    char service[64];
    char username[64];
    char password[MAX_PASSWORD_LENGTH + 1];
} Password;

int main() {
    char input[256];
    int num_passwords = 0;
    Password passwords[MAX_PASSWORDS];

    while(1) {
        printf("Enter a service name (or 'list' to view passwords):\n");
        fgets(input, sizeof(input), stdin);

        if(strcmp(input, "list") == 0) {
            num_passwords = 0;

            printf("Service\tUsername\tPassword\n");
            for(int i = 0; i < MAX_PASSWORDS; i++) {
                if(passwords[i].service[0]!= '\0') {
                    printf("%s\t%s\t********\n", passwords[i].service, passwords[i].username);
                    num_passwords++;
                }
            }

            if(num_passwords == 0) {
                printf("No passwords found.\n");
            }
        } else {
            if(num_passwords >= MAX_PASSWORDS) {
                printf("Maximum number of passwords reached.\n");
                continue;
            }

            char* service = strtok(input, "\n");
            char* username = strtok(NULL, "\n");
            char* password = strtok(NULL, "\n");

            if(service == NULL || username == NULL || password == NULL) {
                printf("Invalid input.\n");
                continue;
            }

            if(strlen(password) < MIN_PASSWORD_LENGTH || strlen(password) > MAX_PASSWORD_LENGTH) {
                printf("Password must be between %d and %d characters long.\n", MIN_PASSWORD_LENGTH, MAX_PASSWORD_LENGTH);
                continue;
            }

            strcpy(passwords[num_passwords].service, service);
            strcpy(passwords[num_passwords].username, username);
            strcpy(passwords[num_passwords].password, password);

            num_passwords++;
        }
    }

    return 0;
}