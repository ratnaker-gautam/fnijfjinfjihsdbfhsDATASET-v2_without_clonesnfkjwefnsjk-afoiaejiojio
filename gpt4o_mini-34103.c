//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <grp.h>
#include <sys/stat.h>
#include <dirent.h>
#include <time.h>

void printFileInfo(const char* filePath) {
    struct stat fileStat;
    if (stat(filePath, &fileStat) < 0) {
        perror("stat");
        return;
    }
    
    printf("File: %s\n", filePath);
    printf("Size: %lld bytes\n", (long long)fileStat.st_size);
    printf("Permissions: %o\n", fileStat.st_mode & 0777);
    printf("Owner: %u\n", fileStat.st_uid);
    printf("Group: %u\n", fileStat.st_gid);
    printf("Last Modified: %s", ctime(&fileStat.st_mtime));
}

void listDirectory(const char* path) {
    struct dirent* entry;
    DIR* dir = opendir(path);
    
    if (dir == NULL) {
        perror("opendir");
        return;
    }
    
    printf("Contents of directory '%s':\n", path);
    while ((entry = readdir(dir)) != NULL) {
        printf(" - %s\n", entry->d_name);
    }
    
    closedir(dir);
}

void changeDirectory(const char* path) {
    if (chdir(path) != 0) {
        perror("chdir");
    } else {
        printf("Changed directory to: %s\n", path);
    }
}

void getCurrentDirectory() {
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("Current directory: %s\n", cwd);
    } else {
        perror("getcwd");
    }
}

void createFile(const char* fileName) {
    FILE* file = fopen(fileName, "w");
    if (file == NULL) {
        perror("fopen");
        return;
    }
    fprintf(file, "Created file: %s\n", fileName);
    fclose(file);
    printf("File created: %s\n", fileName);
}

void deleteFile(const char* fileName) {
    if (remove(fileName) != 0) {
        perror("remove");
    } else {
        printf("File deleted: %s\n", fileName);
    }
}

void showMenu() {
    printf("\nSystem Administration Utility\n");
    printf("1. List Directory\n");
    printf("2. Change Directory\n");
    printf("3. Get Current Directory\n");
    printf("4. Create File\n");
    printf("5. Delete File\n");
    printf("6. Show File Information\n");
    printf("7. Exit\n");
    printf("Choose an option: ");
}

int main() {
    char input[256];
    char filePath[256];
    char directoryPath[256];

    while (1) {
        showMenu();
        fgets(input, sizeof(input), stdin);
        int choice = atoi(input);

        switch (choice) {
            case 1:
                printf("Enter directory path: ");
                fgets(directoryPath, sizeof(directoryPath), stdin);
                directoryPath[strcspn(directoryPath, "\n")] = 0; // Remove newline
                listDirectory(directoryPath);
                break;
            case 2:
                printf("Enter new directory path: ");
                fgets(directoryPath, sizeof(directoryPath), stdin);
                directoryPath[strcspn(directoryPath, "\n")] = 0; // Remove newline
                changeDirectory(directoryPath);
                break;
            case 3:
                getCurrentDirectory();
                break;
            case 4:
                printf("Enter file name to create: ");
                fgets(filePath, sizeof(filePath), stdin);
                filePath[strcspn(filePath, "\n")] = 0; // Remove newline
                createFile(filePath);
                break;
            case 5:
                printf("Enter file name to delete: ");
                fgets(filePath, sizeof(filePath), stdin);
                filePath[strcspn(filePath, "\n")] = 0; // Remove newline
                deleteFile(filePath);
                break;
            case 6:
                printf("Enter file path for information: ");
                fgets(filePath, sizeof(filePath), stdin);
                filePath[strcspn(filePath, "\n")] = 0; // Remove newline
                printFileInfo(filePath);
                break;
            case 7:
                printf("Exiting...\n");
                exit(0);
            default:
                printf("Invalid option, please try again.\n");
        }
    }
    return 0;
}