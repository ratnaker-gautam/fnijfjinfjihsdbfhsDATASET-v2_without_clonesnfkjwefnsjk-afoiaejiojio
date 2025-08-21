//GPT-4o-mini DATASET v1.0 Category: System process viewer ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <ctype.h>

#define BUFFER_SIZE 256

void print_process_info(pid_t pid, const char *name) {
    printf("🦄 Process ID: %d\n", pid);
    printf("✨ Process Name: %s\n", name);
    
    char status_path[BUFFER_SIZE];
    snprintf(status_path, sizeof(status_path), "/proc/%d/status", pid);
    FILE *status_file = fopen(status_path, "r");
    
    if (status_file) {
        char line[BUFFER_SIZE];
        while (fgets(line, sizeof(line), status_file)) {
            if (strncmp(line, "State:", 6) == 0 || 
                strncmp(line, "VmSize:", 7) == 0 || 
                strncmp(line, "Uid:", 4) == 0) {
                printf("📜 %s", line);
            }
        }
        fclose(status_file);
    } else {
        perror("Failed to open status file");
    }

    printf("🌟-----------------------------------🌟\n");
}

int is_number(const char *str) {
    while (*str) {
        if (!isdigit(*str)) {
            return 0;
        }
        str++;
    }
    return 1;
}

void list_processes() {
    DIR *dir;
    struct dirent *entry;
    if (!(dir = opendir("/proc"))) {
        perror("Failed to open /proc directory");
        return;
    }
    
    printf("🎩 Behold the wondrous spectacle of processes! 🎭\n");

    while ((entry = readdir(dir)) != NULL) {
        if (is_number(entry->d_name)) {
            pid_t pid = atoi(entry->d_name);
            char exe_path[BUFFER_SIZE];
            snprintf(exe_path, sizeof(exe_path), "/proc/%d/exe", pid);
            
            char process_name[BUFFER_SIZE];
            ssize_t len = readlink(exe_path, process_name, sizeof(process_name) - 1);
            if (len != -1) {
                process_name[len] = '\0';
                print_process_info(pid, process_name);
            }
        }
    }
    
    closedir(dir);
    printf("🎉 The performance has concluded! 🎤\n");
}

int main() {
    printf("✨ Welcome to the Enchanted Process Viewer! ✨\n");
    printf("🌈 Let us embark on a journey through the realms of running processes! 🌍\n");
    
    list_processes();
    
    return 0;
}