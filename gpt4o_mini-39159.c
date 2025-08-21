//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 50
#define FILE_CONTENT_SIZE 256

typedef struct {
    char name[MAX_FILENAME];
    char content[FILE_CONTENT_SIZE];
    int is_used;
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initialize_file_system(FileSystem *fs) {
    fs->file_count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        fs->files[i].is_used = 0; // mark all files as unused
    }
}

void create_file(FileSystem *fs, const char *filename, const char *content) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full! Cannot create more files.\n");
        return;
    }
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used == 0) {
            strncpy(fs->files[i].name, filename, MAX_FILENAME);
            strncpy(fs->files[i].content, content, FILE_CONTENT_SIZE);
            fs->files[i].is_used = 1;
            fs->file_count++;
            printf("File '%s' created.\n", filename);
            return;
        }
    }
}

void list_files(FileSystem *fs) {
    printf("Listing Files:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used) {
            printf("- %s\n", fs->files[i].name);
        }
    }
}

void read_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, filename) == 0) {
            printf("Content of '%s':\n%s\n", filename, fs->files[i].content);
            return;
        }
    }
    printf("File '%s' not found!\n", filename);
}

void delete_file(FileSystem *fs, const char *filename) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (fs->files[i].is_used && strcmp(fs->files[i].name, filename) == 0) {
            fs->files[i].is_used = 0;
            fs->file_count--;
            printf("File '%s' deleted.\n", filename);
            return;
        }
    }
    printf("File '%s' not found!\n", filename);
}

int main() {
    FileSystem fs;
    initialize_file_system(&fs);

    char command[10];
    char filename[MAX_FILENAME];
    char content[FILE_CONTENT_SIZE];

    while (1) {
        printf("\nCommands: create <filename> <content>, list, read <filename>, delete <filename>, exit\n");
        printf("Enter command: ");
        scanf("%s", command);

        if (strcmp(command, "create") == 0) {
            scanf("%s", filename);
            getchar(); // consume the newline
            printf("Enter content: ");
            fgets(content, sizeof(content), stdin);
            content[strcspn(content, "\n")] = 0; // remove newline
            create_file(&fs, filename, content);
        } else if (strcmp(command, "list") == 0) {
            list_files(&fs);
        } else if (strcmp(command, "read") == 0) {
            scanf("%s", filename);
            read_file(&fs, filename);
        } else if (strcmp(command, "delete") == 0) {
            scanf("%s", filename);
            delete_file(&fs, filename);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting program.\n");
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }

    return 0;
}