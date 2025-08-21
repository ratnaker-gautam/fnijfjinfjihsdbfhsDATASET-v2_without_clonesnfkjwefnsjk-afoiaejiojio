//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <errno.h>

#define MAX_PATH 1024
#define MAX_CMD_LEN 256

void execute_command(const char *command) {
    int status = system(command);
    if (status == -1) {
        perror("system() error");
    }
}

void list_directory(const char *path) {
    struct dirent *entry;
    DIR *dp = opendir(path);

    if (dp == NULL) {
        perror("opendir() error");
        return;
    }

    printf("Listing directory: %s\n", path);
    while ((entry = readdir(dp))) {
        printf("%s\n", entry->d_name);
    }
    closedir(dp);
}

void create_file(const char *file_path) {
    FILE *fp = fopen(file_path, "w");
    if (fp == NULL) {
        perror("fopen() error");
        return;
    }
    fprintf(fp, "This file was created by a C program.\n");
    fclose(fp);
    printf("File created: %s\n", file_path);
}

void change_directory(const char *path) {
    if (chdir(path) == -1) {
        perror("chdir() error");
    } else {
        printf("Changed directory to: %s\n", path);
    }
}

void display_current_directory() {
    char cwd[MAX_PATH];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        printf("Current directory: %s\n", cwd);
    } else {
        perror("getcwd() error");
    }
}

void print_user_info() {
    struct passwd *pw = getpwuid(getuid());
    if (pw) {
        printf("User Name: %s\n", pw->pw_name);
        printf("User ID: %d\n", pw->pw_uid);
        printf("Home Directory: %s\n", pw->pw_dir);
    } else {
        perror("getpwuid() error");
    }
}

void remove_file(const char *file_path) {
    if (remove(file_path) == 0) {
        printf("File removed: %s\n", file_path);
    } else {
        perror("remove() error");
    }
}

void display_help() {
    printf("Simple C System Administration Tool\n");
    printf("Commands:\n");
    printf("  cd <directory>         - Change to specified directory\n");
    printf("  ls <directory>         - List files in specified directory\n");
    printf("  touch <file>           - Create a new file\n");
    printf("  rm <file>              - Remove a file\n");
    printf("  pwd                    - Display the current directory\n");
    printf("  whoami                 - Display user information\n");
    printf("  run <command>          - Execute a shell command\n");
    printf("  exit                   - Exit the program\n");
}

int main() {
    char command[MAX_CMD_LEN];

    printf("Welcome to the C System Administration Tool!\n");
    display_help();

    while (1) {
        printf(">> ");
        if (fgets(command, sizeof(command), stdin) != NULL) {
            // Remove newline character from the input
            command[strcspn(command, "\n")] = 0;

            char *token = strtok(command, " ");
            if (token == NULL) {
                continue; // empty command
            }

            if (strcmp(token, "exit") == 0) {
                printf("Exiting...\n");
                break;
            } else if (strcmp(token, "cd") == 0) {
                token = strtok(NULL, " ");
                if (token) {
                    change_directory(token);
                } else {
                    printf("Error: No directory specified.\n");
                }
            } else if (strcmp(token, "ls") == 0) {
                token = strtok(NULL, " ");
                if (token) {
                    list_directory(token);
                } else {
                    list_directory(".");
                }
            } else if (strcmp(token, "touch") == 0) {
                token = strtok(NULL, " ");
                if (token) {
                    create_file(token);
                } else {
                    printf("Error: No file specified.\n");
                }
            } else if (strcmp(token, "rm") == 0) {
                token = strtok(NULL, " ");
                if (token) {
                    remove_file(token);
                } else {
                    printf("Error: No file specified.\n");
                }
            } else if (strcmp(token, "pwd") == 0) {
                display_current_directory();
            } else if (strcmp(token, "whoami") == 0) {
                print_user_info();
            } else if (strcmp(token, "run") == 0) {
                token = strtok(NULL, "");
                if (token) {
                    execute_command(token);
                } else {
                    printf("Error: No command specified.\n");
                }
            } else {
                printf("Error: Unknown command '%s'.\n", token);
            }
        }
    }

    return 0;
}