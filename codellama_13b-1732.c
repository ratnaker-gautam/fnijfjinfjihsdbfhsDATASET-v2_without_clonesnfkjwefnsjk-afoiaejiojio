//Code Llama-13B DATASET v1.0 Category: File handling ; Style: medieval
/*
 * A medieval-style file handling program
 *
 * This program allows the user to interact with a file using medieval-style commands.
 *
 * Usage: ./medieval_file_handling <file_name>
 *
 * Commands:
 *  - `help`: display this message
 *  - `read`: read the contents of the file
 *  - `write`: write to the file
 *  - `exit`: exit the program
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUF_SIZE 1024

void read_file(FILE *file);
void write_file(FILE *file);

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <file_name>\n", argv[0]);
        return 1;
    }

    FILE *file = fopen(argv[1], "r+");
    if (file == NULL) {
        printf("Error opening file: %s\n", argv[1]);
        return 1;
    }

    char command[BUF_SIZE];
    while (1) {
        printf("> ");
        fgets(command, BUF_SIZE, stdin);
        if (strcmp(command, "help\n") == 0) {
            printf("Available commands:\n");
            printf("  read\n  write\n  exit\n");
        } else if (strcmp(command, "read\n") == 0) {
            read_file(file);
        } else if (strcmp(command, "write\n") == 0) {
            write_file(file);
        } else if (strcmp(command, "exit\n") == 0) {
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    fclose(file);
    return 0;
}

void read_file(FILE *file) {
    char buffer[BUF_SIZE];
    while (fgets(buffer, BUF_SIZE, file) != NULL) {
        printf("%s", buffer);
    }
}

void write_file(FILE *file) {
    char buffer[BUF_SIZE];
    printf("Enter text to write to the file: ");
    fgets(buffer, BUF_SIZE, stdin);
    fputs(buffer, file);
}