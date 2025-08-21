//GEMINI-pro DATASET v1.0 Category: File system simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the file system structure
typedef struct {
    char name[100];
    int size;
    char contents[10000];
} File;

// Define the file system
File files[100];
int num_files = 0;

// Define the commands
typedef enum {
    CMD_LS,
    CMD_CAT,
    CMD_TOUCH,
    CMD_RM,
    CMD_EXIT
} Command;

// Get the command from the user
Command get_command() {
    char input[100];
    printf("> ");
    scanf("%s", input);

    if (strcmp(input, "ls") == 0) {
        return CMD_LS;
    } else if (strcmp(input, "cat") == 0) {
        return CMD_CAT;
    } else if (strcmp(input, "touch") == 0) {
        return CMD_TOUCH;
    } else if (strcmp(input, "rm") == 0) {
        return CMD_RM;
    } else if (strcmp(input, "exit") == 0) {
        return CMD_EXIT;
    } else {
        printf("Invalid command\n");
        return get_command();
    }
}

// List the files in the file system
void ls() {
    for (int i = 0; i < num_files; i++) {
        printf("%s\n", files[i].name);
    }
}

// Concatenate the contents of a file to the console
void cat(char *filename) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, filename) == 0) {
            printf("%s", files[i].contents);
            return;
        }
    }

    printf("File not found\n");
}

// Create a new file in the file system
void touch(char *filename) {
    strcpy(files[num_files].name, filename);
    files[num_files].size = 0;
    files[num_files].contents[0] = '\0';
    num_files++;
}

// Remove a file from the file system
void rm(char *filename) {
    for (int i = 0; i < num_files; i++) {
        if (strcmp(files[i].name, filename) == 0) {
            for (int j = i; j < num_files - 1; j++) {
                files[j] = files[j + 1];
            }
            num_files--;
            return;
        }
    }

    printf("File not found\n");
}

// Run the file system simulation
int main() {
    while (1) {
        Command command = get_command();

        switch (command) {
            case CMD_LS:
                ls();
                break;
            case CMD_CAT:
                char filename[100];
                printf("Enter filename: ");
                scanf("%s", filename);
                cat(filename);
                break;
            case CMD_TOUCH:
                char new_filename[100];
                printf("Enter filename: ");
                scanf("%s", new_filename);
                touch(new_filename);
                break;
            case CMD_RM:
                char del_filename[100];
                printf("Enter filename: ");
                scanf("%s", del_filename);
                rm(del_filename);
                break;
            case CMD_EXIT:
                return 0;
        }
    }
}