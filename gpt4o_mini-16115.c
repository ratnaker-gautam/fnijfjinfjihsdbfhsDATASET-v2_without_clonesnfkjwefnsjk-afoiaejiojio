//GPT-4o-mini DATASET v1.0 Category: Password management ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <getopt.h>

#define MAX_PASSWORDS 100
#define PASSWORD_LENGTH 256

typedef struct {
    char service[PASSWORD_LENGTH];
    char username[PASSWORD_LENGTH];
    char password[PASSWORD_LENGTH];
} PasswordEntry;

PasswordEntry passwordList[MAX_PASSWORDS];
int numEntries = 0;

void addEntry(const char *service, const char *username, const char *password) {
    if (numEntries < MAX_PASSWORDS) {
        strcpy(passwordList[numEntries].service, service);
        strcpy(passwordList[numEntries].username, username);
        strcpy(passwordList[numEntries].password, password);
        numEntries++;
        printf("Added entry for %s.\n", service);
    } else {
        printf("Error: Password storage full.\n");
    }
}

void displayEntries() {
    printf("Stored Passwords:\n");
    for (int i = 0; i < numEntries; i++) {
        printf("Service: %s | Username: %s | Password: %s\n",
               passwordList[i].service,
               passwordList[i].username,
               passwordList[i].password);
    }
}

void removeEntry(const char *service) {
    for (int i = 0; i < numEntries; i++) {
        if (strcmp(passwordList[i].service, service) == 0) {
            // Shift remaining entries down one position
            for (int j = i; j < numEntries - 1; j++) {
                passwordList[j] = passwordList[j + 1];
            }
            numEntries--;
            printf("Removed entry for %s.\n", service);
            return;
        }
    }
    printf("Entry for %s not found.\n", service);
}

void usage() {
    printf("Usage: passmanager -a service username password\n");
    printf("       passmanager -d service\n");
    printf("       passmanager -l\n");
    printf("       passmanager -h\n");
}

int main(int argc, char *argv[]) {
    int opt;

    // Options: -a (add), -d (delete), -l (list), -h (help)
    while ((opt = getopt(argc, argv, "a:d:lh")) != -1) {
        switch (opt) {
            case 'a':
                if (argc < 5) {
                    printf("Insufficient arguments for adding an entry.\n");
                    return 1;
                }
                addEntry(argv[2], argv[3], argv[4]);
                break;
            
            case 'd':
                removeEntry(argv[2]);
                break;
            
            case 'l':
                displayEntries();
                break;
            
            case 'h':
                usage();
                break;
            
            default:
                usage();
                break;
        }
    }

    if (argc == 1) {
        usage();
    }

    return 0;
}