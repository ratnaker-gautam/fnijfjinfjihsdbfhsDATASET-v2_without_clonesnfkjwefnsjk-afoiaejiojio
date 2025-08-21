//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>
#include <dirent.h>

#define MAX_COMMAND_LENGTH 256
#define MAX_PATH_LENGTH 512

void list_directory(const char *path) {
    DIR *d;
    struct dirent *dir;

    d = opendir(path);
    if (d) {
        printf("Listing for %s:\n", path);
        while ((dir = readdir(d)) != NULL) {
            if (strcmp(dir->d_name, ".") != 0 && strcmp(dir->d_name, "..") != 0) {
                printf(" - %s\n", dir->d_name);
            }
        }
        closedir(d);
    } else {
        perror("opendir() error");
    }
}

void create_file(const char *file_path) {
    FILE *file = fopen(file_path, "w");
    if (file) {
        fprintf(file, "This is a sample file created by the filesystem utility.\n");
        fclose(file);
        printf("File created: %s\n", file_path);
    } else {
        perror("Could not create file");
    }
}

void delete_file(const char *file_path) {
    if (remove(file_path) == 0) {
        printf("File deleted: %s\n", file_path);
    } else {
        perror("Could not delete file");
    }
}

void display_file(const char *file_path) {
    char buffer[BUFSIZ];
    FILE *file = fopen(file_path, "r");
    if (file) {
        printf("Contents of %s:\n", file_path);
        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            printf("%s", buffer);
        }
        fclose(file);
    } else {
        perror("Could not open file to display");
    }
}

void change_directory(const char *path) {
    if (chdir(path) == 0) {
        printf("Changed directory to: %s\n", path);
    } else {
        perror("Could not change directory");
    }
}

int main() {
    char command[MAX_COMMAND_LENGTH];
    char path[MAX_PATH_LENGTH];
    char filename[MAX_PATH_LENGTH];

    printf("Welcome to the Creative Filesystem Utility!\n");
    
    while (1) {
        printf("\nEnter command (list, create, delete, display, cd, exit): ");
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        command[strcspn(command, "\n")] = 0; // Remove the newline character

        if (strcmp(command, "list") == 0) {
            printf("Enter directory path (or type '.' for current directory): ");
            fgets(path, MAX_PATH_LENGTH, stdin);
            path[strcspn(path, "\n")] = 0; // Remove the newline character
            list_directory(path);
        } else if (strcmp(command, "create") == 0) {
            printf("Enter filename to create: ");
            fgets(filename, MAX_PATH_LENGTH, stdin);
            filename[strcspn(filename, "\n")] = 0; // Remove the newline character
            create_file(filename);
        } else if (strcmp(command, "delete") == 0) {
            printf("Enter filename to delete: ");
            fgets(filename, MAX_PATH_LENGTH, stdin);
            filename[strcspn(filename, "\n")] = 0; // Remove the newline character
            delete_file(filename);
        } else if (strcmp(command, "display") == 0) {
            printf("Enter filename to display: ");
            fgets(filename, MAX_PATH_LENGTH, stdin);
            filename[strcspn(filename, "\n")] = 0; // Remove the newline character
            display_file(filename);
        } else if (strcmp(command, "cd") == 0) {
            printf("Enter directory path to change to: ");
            fgets(path, MAX_PATH_LENGTH, stdin);
            path[strcspn(path, "\n")] = 0; // Remove the newline character
            change_directory(path);
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the Creative Filesystem Utility. Goodbye!\n");
            break;
        } else {
            printf("Invalid command. Please try again.\n");
        }
    }

    return 0;
}