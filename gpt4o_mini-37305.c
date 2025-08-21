//GPT-4o-mini DATASET v1.0 Category: File system simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_FILES 100
#define FILENAME_LENGTH 32
#define MAX_COMMAND_LENGTH 128

typedef enum {
    FILE_TYPE_BINARY,
    FILE_TYPE_TEXT,
    FILE_TYPE_AUDIO,
    FILE_TYPE_VIDEO,
    FILE_TYPE_UNKNOWN
} FileType;

typedef struct {
    char name[FILENAME_LENGTH];
    FileType type;
    time_t creationTime;
    int size; // in bytes
} File;

typedef struct {
    File files[MAX_FILES];
    int fileCount;
} FileSystem;

void initializeFileSystem(FileSystem* fs) {
    fs->fileCount = 0;
}

void addFile(FileSystem* fs, const char* name, FileType type, int size) {
    if (fs->fileCount >= MAX_FILES) {
        printf("Error: File system is full. Cannot add more files.\n");
        return;
    }

    strncpy(fs->files[fs->fileCount].name, name, FILENAME_LENGTH);
    fs->files[fs->fileCount].type = type;
    fs->files[fs->fileCount].creationTime = time(NULL);
    fs->files[fs->fileCount].size = size;

    fs->fileCount++;
    printf("File '%s' added to the file system.\n", name);
}

void removeFile(FileSystem* fs, const char* name) {
    for (int i = 0; i < fs->fileCount; i++) {
        if (strcmp(fs->files[i].name, name) == 0) {
            for (int j = i; j < fs->fileCount - 1; j++) {
                fs->files[j] = fs->files[j + 1];
            }
            fs->fileCount--;
            printf("File '%s' removed from the file system.\n", name);
            return;
        }
    }
    printf("Error: File '%s' not found.\n", name);
}

void listFiles(const FileSystem* fs) {
    printf("---- CyberJunk Files List ----\n");
    for (int i = 0; i < fs->fileCount; i++) {
        printf("Name: %s, Type: %d, Size: %d bytes, Created: %s", 
               fs->files[i].name, 
               fs->files[i].type, 
               fs->files[i].size, 
               ctime(&fs->files[i].creationTime));
    }
    if (fs->fileCount == 0) {
        printf("No files in the system.\n");
    }
}

FileType getFileType(const char* name) {
    if (strstr(name, ".bin")) return FILE_TYPE_BINARY;
    else if (strstr(name, ".txt")) return FILE_TYPE_TEXT;
    else if (strstr(name, ".mp3")) return FILE_TYPE_AUDIO;
    else if (strstr(name, ".mp4")) return FILE_TYPE_VIDEO;
    return FILE_TYPE_UNKNOWN;
}

void displayHelp() {
    printf("Usage:\n");
    printf("  add <filename> <size> - Add a new file.\n");
    printf("  remove <filename> - Remove an existing file.\n");
    printf("  list - List all files in the system.\n");
    printf("  help - Display this help message.\n");
    printf("  exit - Exit the program.\n");
}

int main() {
    char command[MAX_COMMAND_LENGTH];
    char filename[FILENAME_LENGTH];
    int size;
    FileSystem fs;

    initializeFileSystem(&fs);
    printf("Welcome to the Cyberpunk File System Simulator. Type 'help' for commands.\n");

    while (1) {
        printf("> ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove the newline character.

        if (strncmp(command, "add", 3) == 0) {
            sscanf(command + 4, "%s %d", filename, &size);
            addFile(&fs, filename, getFileType(filename), size);
        } 
        else if (strncmp(command, "remove", 6) == 0) {
            sscanf(command + 7, "%s", filename);
            removeFile(&fs, filename);
        } 
        else if (strcmp(command, "list") == 0) {
            listFiles(&fs);
        } 
        else if (strcmp(command, "help") == 0) {
            displayHelp();
        } 
        else if (strcmp(command, "exit") == 0) {
            printf("Exiting Cyberpunk File System Simulator. Stay safe in the neon shadows.\n");
            break;
        } 
        else {
            printf("Error: Invalid command. Type 'help' for a list of commands.\n");
        }
    }

    return 0;
}