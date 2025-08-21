//GPT-4o-mini DATASET v1.0 Category: System process viewer ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <time.h>

#define PROC_DIR "/proc"
#define CMDLINE_SIZE 256
#define STATUS_SIZE 512

typedef struct {
    pid_t pid;
    char name[CMDLINE_SIZE];
    char state[4];
} ProcessInfo;

void get_process_info(pid_t pid, ProcessInfo *proc_info) {
    char path[CMDLINE_SIZE];
    snprintf(path, sizeof(path), "%s/%d/cmdline", PROC_DIR, pid);
    
    FILE *cmdline_file = fopen(path, "r");
    if (cmdline_file) {
        fread(proc_info->name, sizeof(char), CMDLINE_SIZE, cmdline_file);
        fclose(cmdline_file);
    } else {
        snprintf(proc_info->name, sizeof(proc_info->name), "Unknown");
    }

    snprintf(path, sizeof(path), "%s/%d/status", PROC_DIR, pid);
    FILE *status_file = fopen(path, "r");
    if (status_file) {
        char line[STATUS_SIZE];
        while (fgets(line, sizeof(line), status_file)) {
            if (sscanf(line, "State:\t%3s", proc_info->state) == 1) {
                break;
            }
        }
        fclose(status_file);
    } else {
        strncpy(proc_info->state, "N/A", sizeof(proc_info->state));
    }
}

void display_process_info(ProcessInfo *proc_info) {
    printf("PID: %d | Name: %s | State: %s\n", proc_info->pid, proc_info->name, proc_info->state);
}

void list_processes() {
    DIR *proc_dir = opendir(PROC_DIR);
    if (!proc_dir) {
        perror("Failed to open proc directory");
        exit(EXIT_FAILURE);
    }

    struct dirent *entry;
    while ((entry = readdir(proc_dir)) != NULL) {
        if (isdigit(entry->d_name[0])) {
            pid_t pid = atoi(entry->d_name);
            ProcessInfo proc_info;
            proc_info.pid = pid;
            get_process_info(pid, &proc_info);
            display_process_info(&proc_info);
        }
    }
    closedir(proc_dir);
}

void print_header() {
    printf("------------------------------------------------\n");
    printf("                 System Process Viewer          \n");
    printf("------------------------------------------------\n");
    printf(" PID  | Name                                 | State \n");
    printf("------------------------------------------------\n");
}

int main() {
    print_header();
    list_processes();
    printf("------------------------------------------------\n");
    return 0;
}