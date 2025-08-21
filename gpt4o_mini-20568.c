//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 10
#define MAX_FILENAME_LENGTH 50
#define MAX_FILE_CONTENT 256

typedef struct {
    char name[MAX_FILENAME_LENGTH];
    char content[MAX_FILE_CONTENT];
    int is_used;
} File;

File file_system[MAX_FILES];

void init_file_system() {
    for (int i = 0; i < MAX_FILES; i++) {
        file_system[i].is_used = 0;
    }
}

void create_file(const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_system[i].is_used) {
            strncpy(file_system[i].name, filename, MAX_FILENAME_LENGTH);
            file_system[i].is_used = 1;
            printf("File '%s' created successfully.\n", filename);
            return;
        }
    }
    printf("Error: File system is full! Cannot create file '%s'.\n", filename);
}

void delete_file(const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used && strcmp(file_system[i].name, filename) == 0) {
            file_system[i].is_used = 0;
            printf("File '%s' deleted successfully.\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

void write_file(const char *filename, const char *content) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used && strcmp(file_system[i].name, filename) == 0) {
            strncpy(file_system[i].content, content, MAX_FILE_CONTENT);
            printf("Content written to file '%s'.\n", filename);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

void read_file(const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used && strcmp(file_system[i].name, filename) == 0) {
            printf("Reading file '%s': %s\n", filename, file_system[i].content);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", filename);
}

void list_files() {
    printf("List of files:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_system[i].is_used) {
            printf(" - %s\n", file_system[i].name);
        }
    }
}

int main() {
    char command[100];
    char filename[MAX_FILENAME_LENGTH];
    char content[MAX_FILE_CONTENT];

    init_file_system();

    printf("=== Retro File System Simulation ===\n");
    printf("Commands: create <filename>, delete <filename>, write <filename> <content>, read <filename>, list, exit\n");

    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "create ", 7) == 0) {
            sscanf(command + 7, "%s", filename);
            create_file(filename);
        } else if (strncmp(command, "delete ", 7) == 0) {
            sscanf(command + 7, "%s", filename);
            delete_file(filename);
        } else if (strncmp(command, "write ", 6) == 0) {
            sscanf(command + 6, "%s %[^\n]", filename, content);
            write_file(filename, content);
        } else if (strncmp(command, "read ", 5) == 0) {
            sscanf(command + 5, "%s", filename);
            read_file(filename);
        } else if (strcmp(command, "list") == 0) {
            list_files();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the simulation. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}