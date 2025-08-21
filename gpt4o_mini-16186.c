//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <dirent.h>

#define MAX_CMD_LENGTH 256
#define COMMAND_COUNT 6

typedef void (*command_fn)(void);

// Function Prototypes
void list_files(void);
void create_file(void);
void delete_file(void);
void read_file(void);
void write_file(void);
void exit_program(void);

// Command Struct
typedef struct {
    const char *name;
    command_fn func;
} Command;

// Command List
Command commands[COMMAND_COUNT] = {
    {"List Files", list_files},
    {"Create File", create_file},
    {"Delete File", delete_file},
    {"Read File", read_file},
    {"Write File", write_file},
    {"Exit", exit_program}
};

// Function to list files in the current directory.
void list_files(void) {
    struct dirent *de;
    DIR *dr = opendir(".");

    if (dr == NULL) {
        printf("Could not open current directory.\n");
        return;
    }

    printf("\nList of files in the current directory:\n");
    while ((de = readdir(dr)) != NULL) {
        printf("%s\n", de->d_name);
    }
    closedir(dr);
}

// Function to create a file and write a message into it.
void create_file(void) {
    char filename[MAX_CMD_LENGTH];
    printf("\nEnter the name of the file to create: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0;  // Remove newline

    FILE *file = fopen(filename, "w");
    if (file) {
        fprintf(file, "This is a newly created file: %s\n", filename);
        fclose(file);
        printf("File '%s' created successfully.\n", filename);
    } else {
        printf("Could not create file '%s'.\n", filename);
    }
}

// Function to delete a file.
void delete_file(void) {
    char filename[MAX_CMD_LENGTH];
    printf("\nEnter the name of the file to delete: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0;  // Remove newline

    if (remove(filename) == 0) {
        printf("File '%s' deleted successfully.\n", filename);
    } else {
        printf("Could not delete file '%s'. Check if it exists.\n", filename);
    }
}

// Function to read a file's content.
void read_file(void) {
    char filename[MAX_CMD_LENGTH];
    printf("\nEnter the name of the file to read: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0;  // Remove newline

    FILE *file = fopen(filename, "r");
    if (file) {
        char line[MAX_CMD_LENGTH];
        printf("Reading file '%s':\n", filename);
        while (fgets(line, sizeof(line), file) != NULL) {
            printf("%s", line);
        }
        fclose(file);
    } else {
        printf("Could not read file '%s'. It may not exist.\n", filename);
    }
}

// Function to write content into an existing file.
void write_file(void) {
    char filename[MAX_CMD_LENGTH];
    printf("\nEnter the name of the file to write to: ");
    fgets(filename, sizeof(filename), stdin);
    filename[strcspn(filename, "\n")] = 0;  // Remove newline

    FILE *file = fopen(filename, "a");
    if (file) {
        char content[MAX_CMD_LENGTH];
        printf("Enter content to write (type 'exit' to finish):\n");
        while (1) {
            fgets(content, sizeof(content), stdin);
            if (strcmp(content, "exit\n") == 0) break;
            fprintf(file, "%s", content);
        }
        fclose(file);
        printf("Content written to '%s' successfully.\n", filename);
    } else {
        printf("Could not write to file '%s'. It may not exist.\n", filename);
    }
}

// Function to exit the program.
void exit_program(void) {
    printf("\nExiting the file management program. Goodbye!\n");
    exit(0);
}

// Main function: The heart of the contorted labyrinth.
int main(void) {
    char input[MAX_CMD_LENGTH];
    
    printf("Welcome to the Mind-Bending File Management System!\n");
    
    while (1) {
        printf("\nAvailable commands:\n");
        for (int i = 0; i < COMMAND_COUNT; i++) {
            printf("%d. %s\n", i + 1, commands[i].name);
        }
        printf("Choose a command (1-%d): ", COMMAND_COUNT);
        fgets(input, sizeof(input), stdin);
        
        int choice = atoi(input);
        if (choice < 1 || choice > COMMAND_COUNT) {
            printf("Invalid command. Try again.\n");
        } else {
            commands[choice - 1].func();
        }
    }

    return 0;
}