//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_DIRS 50
#define MAX_FILENAME_LENGTH 50
#define MAX_DIRNAME_LENGTH 50

typedef struct {
    char name[MAX_FILENAME_LENGTH];
} File;

typedef struct {
    char name[MAX_DIRNAME_LENGTH];
    File files[MAX_FILES];
    int file_count;
} Directory;

typedef struct {
    Directory dirs[MAX_DIRS];
    int dir_count;
} FileSystem;

void initializeFileSystem(FileSystem *fs) {
    fs->dir_count = 0;
}

void createDirectory(FileSystem *fs, const char *name) {
    if (fs->dir_count >= MAX_DIRS) {
        printf("Maximum directory limit reached.\n");
        return;
    }
    strcpy(fs->dirs[fs->dir_count].name, name);
    fs->dirs[fs->dir_count].file_count = 0;
    fs->dir_count++;
    printf("Directory '%s' created.\n", name);
}

void createFile(FileSystem *fs, const char *dir_name, const char *file_name) {
    for (int i = 0; i < fs->dir_count; i++) {
        if (strcmp(fs->dirs[i].name, dir_name) == 0) {
            if (fs->dirs[i].file_count >= MAX_FILES) {
                printf("Maximum file limit in directory '%s' reached.\n", dir_name);
                return;
            }
            strcpy(fs->dirs[i].files[fs->dirs[i].file_count].name, file_name);
            fs->dirs[i].file_count++;
            printf("File '%s' created in directory '%s'.\n", file_name, dir_name);
            return;
        }
    }
    printf("Directory '%s' not found.\n", dir_name);
}

void listDirectoryContents(FileSystem *fs, const char *dir_name) {
    for (int i = 0; i < fs->dir_count; i++) {
        if (strcmp(fs->dirs[i].name, dir_name) == 0) {
            printf("Contents of directory '%s':\n", dir_name);
            for (int j = 0; j < fs->dirs[i].file_count; j++) {
                printf("  File: %s\n", fs->dirs[i].files[j].name);
            }
            return;
        }
    }
    printf("Directory '%s' not found.\n", dir_name);
}

void displayHelp() {
    printf("Commands:\n");
    printf("  mkdir <directory_name>  - Create a new directory.\n");
    printf("  touch <directory_name> <file_name> - Create a new file in a directory.\n");
    printf("  ls <directory_name> - List files in a directory.\n");
    printf("  exit - Exit the program.\n");
}

int main() {
    FileSystem fs;
    char command[256];
    char dir_name[MAX_DIRNAME_LENGTH];
    char file_name[MAX_FILENAME_LENGTH];

    initializeFileSystem(&fs);
    displayHelp();

    while (1) {
        printf("\n> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strncmp(command, "mkdir ", 6) == 0) {
            sscanf(command + 6, "%s", dir_name);
            createDirectory(&fs, dir_name);
        } else if (strncmp(command, "touch ", 6) == 0) {
            sscanf(command + 6, "%s %s", dir_name, file_name);
            createFile(&fs, dir_name, file_name);
        } else if (strncmp(command, "ls ", 3) == 0) {
            sscanf(command + 3, "%s", dir_name);
            listDirectoryContents(&fs, dir_name);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting...\n");
            break;
        } else {
            printf("Unknown command. Type 'help' for commands.\n");
        }
    }
    return 0;
}