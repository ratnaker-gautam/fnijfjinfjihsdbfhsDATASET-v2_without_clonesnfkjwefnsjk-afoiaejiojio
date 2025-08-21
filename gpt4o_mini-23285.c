//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 50

typedef struct {
    char name[FILENAME_LENGTH];
    char content[256];
    int size;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize(FileSystem *fs) {
    fs->file_count = 0;
}

void create_file(FileSystem *fs, const char *name, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full! Cannot create more files.\n");
        return;
    }
    strcpy(fs->files[fs->file_count].name, name);
    strcpy(fs->files[fs->file_count].content, content);
    fs->files[fs->file_count].size = strlen(content);
    fs->file_count++;
    printf("File '%s' created successfully.\n", name);
}

void delete_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("File '%s' deleted successfully.\n", name);
            return;
        }
    }
    printf("File '%s' not found!\n", name);
}

void list_files(FileSystem *fs) {
    if (fs->file_count == 0) {
        printf("No files in the file system.\n");
        return;
    }
    printf("Listing files:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf(" - %s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

void read_file(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Reading file '%s':\n", name);
            printf("%s\n", fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found!\n", name);
}

void show_help() {
    printf("Commands:\n");
    printf("  create <filename> <content>  - Create a new file\n");
    printf("  delete <filename>             - Delete a file\n");
    printf("  list                           - List all files\n");
    printf("  read <filename>               - Read a file\n");
    printf("  help                           - Show this help\n");
    printf("  quit                           - Exit the program\n");
}

int main() {
    FileSystem fs;
    initialize(&fs);

    char command[300];
    show_help();

    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character

        char *cmd = strtok(command, " ");
        if (cmd == NULL) continue;

        if (strcmp(cmd, "create") == 0) {
            char *filename = strtok(NULL, " ");
            char *content = strtok(NULL, "\0");
            if (filename && content) {
                create_file(&fs, filename, content);
            } else {
                printf("Usage: create <filename> <content>\n");
            }
        } else if (strcmp(cmd, "delete") == 0) {
            char *filename = strtok(NULL, " ");
            if (filename) {
                delete_file(&fs, filename);
            } else {
                printf("Usage: delete <filename>\n");
            }
        } else if (strcmp(cmd, "list") == 0) {
            list_files(&fs);
        } else if (strcmp(cmd, "read") == 0) {
            char *filename = strtok(NULL, " ");
            if (filename) {
                read_file(&fs, filename);
            } else {
                printf("Usage: read <filename>\n");
            }
        } else if (strcmp(cmd, "help") == 0) {
            show_help();
        } else if (strcmp(cmd, "quit") == 0) {
            printf("Exiting the file system simulation.\n");
            break;
        } else {
            printf("Unknown command! Type 'help' for a list of commands.\n");
        }
    }

    return 0;
}