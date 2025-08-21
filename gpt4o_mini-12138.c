//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pwd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <dirent.h>
#include <time.h>

void log_event(const char *message) {
    FILE *log_file = fopen("sysadmin_log.txt", "a");
    if (log_file == NULL) {
        perror("Error opening log file");
        return;
    }
    fprintf(log_file, "%s: %s\n", message, ctime(&(time_t){time(NULL)}));
    fclose(log_file);
}

void list_users() {
    struct passwd *pw;
    setpwent();
    printf("List of users:\n");
    while ((pw = getpwent()) != NULL) {
        printf("Username: %s, UID: %d, GID: %d\n", pw->pw_name, pw->pw_uid, pw->pw_gid);
    }
    endpwent();
}

void check_disk_usage() {
    printf("Checking disk usage:\n");
    system("df -h");
}

void list_processes() {
    printf("List of running processes:\n");
    system("ps aux");
}

void check_file_permissions(const char *file_path) {
    struct stat file_stat;
    if (stat(file_path, &file_stat) == -1) {
        perror("Could not retrieve file information");
        return;
    }
    printf("Permissions for %s: ", file_path);
    printf( (file_stat.st_mode & S_IRUSR) ? "r" : "-");
    printf( (file_stat.st_mode & S_IWUSR) ? "w" : "-");
    printf( (file_stat.st_mode & S_IXUSR) ? "x" : "-");
    printf( (file_stat.st_mode & S_IRGRP) ? "r" : "-");
    printf( (file_stat.st_mode & S_IWGRP) ? "w" : "-");
    printf( (file_stat.st_mode & S_IXGRP) ? "x" : "-");
    printf( (file_stat.st_mode & S_IROTH) ? "r" : "-");
    printf( (file_stat.st_mode & S_IWOTH) ? "w" : "-");
    printf( (file_stat.st_mode & S_IXOTH) ? "x" : "-");
    printf("\n");
}

void create_directory(const char *dir_name) {
    if (mkdir(dir_name, 0755) == -1) {
        perror("Failed to create directory");
    } else {
        printf("Directory '%s' created successfully.\n", dir_name);
        log_event("Created directory");
    }
}

void remove_directory(const char *dir_name) {
    if (rmdir(dir_name) == -1) {
        perror("Failed to remove directory");
    } else {
        printf("Directory '%s' removed successfully.\n", dir_name);
        log_event("Removed directory");
    }
}

void show_help() {
    printf("System Administration Utility\n");
    printf("Available commands:\n");
    printf("1. list_users - Lists all system users\n");
    printf("2. check_disk_usage - Checks disk usage\n");
    printf("3. list_processes - Lists running processes\n");
    printf("4. check_file_permissions <file_path> - Checks permissions of a file\n");
    printf("5. create_directory <dir_name> - Creates a directory\n");
    printf("6. remove_directory <dir_name> - Removes a directory\n");
    printf("7. help - Shows this help message\n");
    printf("Type 'exit' to quit the program.\n");
}

int main() {
    char command[256];
    
    printf("Welcome to the System Administration Utility!\n");
    show_help();

    while (1) {
        printf("Enter a command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove the newline
        
        if (strcmp(command, "list_users") == 0) {
            list_users();
        } else if (strcmp(command, "check_disk_usage") == 0) {
            check_disk_usage();
        } else if (strcmp(command, "list_processes") == 0) {
            list_processes();
        } else if (strncmp(command, "check_file_permissions", 23) == 0) {
            char file_path[256];
            sscanf(command + 23, "%s", file_path);
            check_file_permissions(file_path);
        } else if (strncmp(command, "create_directory", 16) == 0) {
            char dir_name[256];
            sscanf(command + 16, "%s", dir_name);
            create_directory(dir_name);
        } else if (strncmp(command, "remove_directory", 16) == 0) {
            char dir_name[256];
            sscanf(command + 16, "%s", dir_name);
            remove_directory(dir_name);
        } else if (strcmp(command, "help") == 0) {
            show_help();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting the program. Goodbye!\n");
            break;
        } else {
            printf("Unknown command. Type 'help' for a list of commands.\n");
        }
    }

    return 0;
}