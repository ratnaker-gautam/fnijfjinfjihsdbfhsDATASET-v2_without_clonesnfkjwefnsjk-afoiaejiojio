//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <signal.h>
#include <time.h>
#include <pwd.h>

void create_log_file() {
    int fd = open("/var/log/sysadmin_program.log", O_CREAT | O_WRONLY | O_APPEND, 0644);
    if (fd == -1) {
        perror("Failed to create log file");
        exit(EXIT_FAILURE);
    }
    dprintf(fd, "Log file created at %s\n", ctime(&(time_t){time(NULL)}));
    close(fd);
}

void log_message(const char* message) {
    int fd = open("/var/log/sysadmin_program.log", O_WRONLY | O_APPEND);
    if (fd == -1) {
        perror("Failed to open log file");
        return;
    }
    dprintf(fd, "%s: %s\n", ctime(&(time_t){time(NULL)}), message);
    close(fd);
}

void handle_sigint(int sig) {
    log_message("Termination signal received. Cleaning up.");
    exit(0);
}

void check_disk_space() {
    FILE* fp = popen("df -h", "r");
    if (fp == NULL) {
        log_message("Failed to run df command.");
        return;
    }
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        log_message(buffer);
    }
    pclose(fp);
}

void display_memory_usage() {
    FILE* fp = popen("free -h", "r");
    if (fp == NULL) {
        log_message("Failed to run free command.");
        return;
    }
    char buffer[256];
    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        log_message(buffer);
    }
    pclose(fp);
}

void list_users() {
    struct passwd *pw;
    while ((pw = getpwent()) != NULL) {
        log_message(pw->pw_name);
    }
    endpwent();
}

void listen_for_commands() {
    char command[256];
    while (1) {
        printf("Enter command (disk, mem, users, exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove newline
        
        if (strcmp(command, "disk") == 0) {
            check_disk_space();
        } else if (strcmp(command, "mem") == 0) {
            display_memory_usage();
        } else if (strcmp(command, "users") == 0) {
            list_users();
        } else if (strcmp(command, "exit") == 0) {
            log_message("Exiting the program.");
            break;
        } else {
            log_message("Invalid command.");
        }
    }
}

int main() {
    signal(SIGINT, handle_sigint);
    
    create_log_file();
    log_message("System Administration Program Started.");
    
    listen_for_commands();
    
    log_message("Program terminated.");
    return 0;
}