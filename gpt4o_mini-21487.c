//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>

#define MAX_LENGTH 256
#define MAX_COMMANDS 10

void castle_greetings() {
    printf("Welcome to the Medieval Shell, brave traveler!\n");
    printf("You may command the realm with the following spells:\n");
    printf("1. 'ls' to behold the treasures.\n");
    printf("2. 'cd <path>' to traverse the lands.\n");
    printf("3. 'exit' to depart from this realm.\n");
}

void list_treasures() {
    DIR *dir;
    struct dirent *entry;

    dir = opendir(".");
    if (dir == NULL) {
        perror("Could not open the current directory");
        return;
    }

    printf("Treasures available in the current directory:\n");
    while ((entry = readdir(dir)) != NULL) {
        printf("   - %s\n", entry->d_name);
    }
    closedir(dir);
}

void change_directory(char *path) {
    if (chdir(path) == -1) {
        perror("Could not traverse to the desired land");
    } else {
        printf("You have ventured into: %s\n", path);
    }
}

void spell_executor(char *command) {
    char *args[MAX_COMMANDS];
    char *token;
    int i = 0;

    token = strtok(command, " ");
    while (token != NULL && i < MAX_COMMANDS - 1) {
        args[i++] = token;
        token = strtok(NULL, " ");
    }
    args[i] = NULL;

    if (execvp(args[0], args) == -1) {
        perror("An error occurred while executing the command");
    }
}

int main() {
    char command[MAX_LENGTH];

    castle_greetings();

    while (1) {
        printf("Enter your command, noble knight: ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            perror("Failed to read command");
            continue;
        }

        // Removing the newline character at the end of the command
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "exit") == 0) {
            printf("Departing this realm, farewell!\n");
            break;
        } else if (strcmp(command, "ls") == 0) {
            list_treasures();
        } else if (strncmp(command, "cd ", 3) == 0) {
            change_directory(command + 3);
        } else {
            printf("Unrecognized incantation: '%s'.\n", command);
        }
    }
    
    return 0;
}