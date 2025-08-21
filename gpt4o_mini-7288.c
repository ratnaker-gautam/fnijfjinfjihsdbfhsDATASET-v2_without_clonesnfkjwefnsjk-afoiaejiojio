//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/statvfs.h>
#include <unistd.h>
#include <dirent.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>

void display_system_info() {
    printf("\n--- System Information ---\n");
    system("uname -a");
}

void check_disk_usage() {
    struct statvfs stat;

    if (statvfs("/", &stat) != 0) {
        perror("statvfs");
        return;
    }

    unsigned long total = stat.f_blocks * stat.f_frsize;
    unsigned long free = stat.f_bfree * stat.f_frsize;
    unsigned long used = total - free;

    printf("\n--- Disk Usage ---\n");
    printf("Total: %lu bytes\n", total);
    printf("Used: %lu bytes\n", used);
    printf("Free: %lu bytes\n", free);
}

void list_active_processes() {
    printf("\n--- Active Processes ---\n");
    system("ps aux");
}

void list_files_in_directory(const char* dir_path) {
    struct dirent *entry;
    DIR *dp = opendir(dir_path);

    if (dp == NULL) {
        perror("opendir");
        return;
    }

    printf("\n--- Files in '%s' ---\n", dir_path);
    while ((entry = readdir(dp))) {
        printf("%s\n", entry->d_name);
    }
    closedir(dp);
}

void file_management_menu() {
    char command[256];
    printf("\n--- File Management ---\n");
    printf("Enter a shell command (e.g., 'ls', 'cp', 'mv', 'rm') or type 'exit' to return: ");
    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "exit") == 0) {
            break;
        }

        system(command);
    }
}

void show_help() {
    printf("\n--- Help ---\n");
    printf("1. 'info' - Display system information\n");
    printf("2. 'disk' - Check disk usage\n");
    printf("3. 'process' - List active processes\n");
    printf("4. 'files <directory>' - List files in a directory\n");
    printf("5. 'filemanage' - File management menu\n");
    printf("6. 'exit' - Exit the application\n");
}

int main() {
    char command[256];

    printf("Welcome to the System Administration Tool!\n");
    show_help();

    while (1) {
        printf("\n> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline character

        if (strcmp(command, "info") == 0) {
            display_system_info();
        } else if (strcmp(command, "disk") == 0) {
            check_disk_usage();
        } else if (strcmp(command, "process") == 0) {
            list_active_processes();
        } else if (strncmp(command, "files ", 6) == 0) {
            list_files_in_directory(command + 6);
        } else if (strcmp(command, "filemanage") == 0) {
            file_management_menu();
        } else if (strcmp(command, "help") == 0) {
            show_help();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting System Administration Tool. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Type 'help' for available commands.\n");
        }
    }

    return 0;
}