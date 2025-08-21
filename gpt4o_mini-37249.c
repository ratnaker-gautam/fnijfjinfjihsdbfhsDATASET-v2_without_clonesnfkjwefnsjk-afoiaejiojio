//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILES 100
#define MAX_FILENAME 256

typedef struct {
    char name[MAX_FILENAME];
    char data[512]; // Each file can have 512 bytes of data
    int size; // Actual size of data
} File;

typedef struct {
    File files[MAX_FILES];
    int file_count;
} FileSystem;

void initFileSystem(FileSystem *fs) {
    fs->file_count = 0;
}

void createFile(FileSystem *fs, const char *name) {
    if (fs->file_count >= MAX_FILES) {
        printf("File system is full. Cannot create file: %s\n", name);
        return;
    }
    strcpy(fs->files[fs->file_count].name, name);
    fs->files[fs->file_count].size = 0; // Size is 0 initially
    fs->file_count++;
    printf("Created file: %s\n", name);
}

void writeFile(FileSystem *fs, const char *name, const char *data) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            int data_length = strlen(data);
            if (data_length + fs->files[i].size > 512) {
                printf("Not enough space in file: %s\n", name);
                return;
            }
            strcpy(fs->files[i].data + fs->files[i].size, data);
            fs->files[i].size += data_length;
            printf("Wrote to file: %s\n", name);
            return;
        }
    }
    printf("File not found: %s\n", name);
}

void readFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            printf("Contents of %s: %s\n", name, fs->files[i].data);
            return;
        }
    }
    printf("File not found: %s\n", name);
}

void deleteFile(FileSystem *fs, const char *name) {
    for (int i = 0; i < fs->file_count; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->file_count - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->file_count--;
            printf("Deleted file: %s\n", name);
            return;
        }
    }
    printf("File not found: %s\n", name);
}

void listFiles(FileSystem *fs) {
    printf("Files in the system:\n");
    for (int i = 0; i < fs->file_count; i++) {
        printf(" - %s (%d bytes)\n", fs->files[i].name, fs->files[i].size);
    }
}

int main() {
    FileSystem fs;
    initFileSystem(&fs);

    char command[100], filename[MAX_FILENAME], data[512];

    while (1) {
        printf("\nEnter command (create, write, read, delete, list, exit): ");
        scanf("%s", command);

        if (strcmp(command, "create") == 0) {
            printf("Enter filename: ");
            scanf("%s", filename);
            createFile(&fs, filename);
        } else if (strcmp(command, "write") == 0) {
            printf("Enter filename: ");
            scanf("%s", filename);
            printf("Enter data to write: ");
            scanf(" %[^\n]", data);
            writeFile(&fs, filename, data);
        } else if (strcmp(command, "read") == 0) {
            printf("Enter filename: ");
            scanf("%s", filename);
            readFile(&fs, filename);
        } else if (strcmp(command, "delete") == 0) {
            printf("Enter filename: ");
            scanf("%s", filename);
            deleteFile(&fs, filename);
        } else if (strcmp(command, "list") == 0) {
            listFiles(&fs);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the file system simulation...\n");
            break;
        } else {
            printf("Unknown command: %s\n", command);
        }
    }

    return 0;
}