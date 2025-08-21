//GPT-4o-mini DATASET v1.0 Category: System process viewer ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <ctype.h>
#include <dirent.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <signal.h>

#define PROC_DIR "/proc"
#define STATUS_FILE "status"
#define BUF_SIZE 1024
#define NAME_SIZE 256

typedef struct {
    int pid;
    char name[NAME_SIZE];
    char state[16];
    int ppid;
    int pgrp;
    int session;
    int tty_nr;
    int tpgid;
    unsigned long flags;
    unsigned long minflt;
    unsigned long cminflt;
    unsigned long majflt;
    unsigned long cmajflt;
    unsigned long utime;
    unsigned long stime;
} ProcessInfo;

void read_status_file(int pid, ProcessInfo* proc) {
    char path[BUF_SIZE];
    snprintf(path, sizeof(path), "%s/%d/%s", PROC_DIR, pid, STATUS_FILE);
    
    FILE* fp = fopen(path, "r");
    if (fp == NULL) {
        perror("Failed to open status file");
        return;
    }

    char line[BUF_SIZE];
    while (fgets(line, sizeof(line), fp) != NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            sscanf(line, "Name:\t%s", proc->name);
        } else if (strncmp(line, "Pid:", 4) == 0) {
            sscanf(line, "Pid:\t%d", &proc->pid);
        } else if (strncmp(line, "State:", 6) == 0) {
            sscanf(line, "State:\t%s", proc->state);
        } else if (strncmp(line, "PPid:", 5) == 0) {
            sscanf(line, "PPid:\t%d", &proc->ppid);
        } else if (strncmp(line, "Tgid:", 5) == 0) {
            sscanf(line, "Tgid:\t%d", &proc->pgrp);
        } else if (strncmp(line, "Uid:", 4) == 0) {
            sscanf(line, "Uid:\t%d", &proc->tty_nr); // Using the field as a placeholder
        } // You can add more fields here if needed
    }

    fclose(fp);
}

void print_process_info(const ProcessInfo* proc) {
    printf("PID: %d\n", proc->pid);
    printf("Name: %s\n", proc->name);
    printf("State: %s\n", proc->state);
    printf("PPID: %d\n", proc->ppid);
    printf("PGRP: %d\n", proc->pgrp);
    printf("TTY: %d\n", proc->tty_nr);
    printf("----------------------------------\n");
}

void list_all_processes() {
    struct dirent *entry;
    DIR *dp = opendir(PROC_DIR);
    
    if (dp == NULL) {
        perror("opendir");
        return;
    }

    while ((entry = readdir(dp)) != NULL) {
        if (isdigit(entry->d_name[0])) {
            ProcessInfo proc = {0};
            read_status_file(atoi(entry->d_name), &proc);
            print_process_info(&proc);
        }
    }
    
    closedir(dp);
}

void show_usage(const char* prog_name) {
    printf("Usage: %s [options]\n", prog_name);
    printf("Options:\n");
    printf("  -h         Show this help message\n");
}

int main(int argc, char* argv[]) {
    int opt;
    while ((opt = getopt(argc, argv, "h")) != -1) {
        switch (opt) {
            case 'h':
                show_usage(argv[0]);
                return EXIT_SUCCESS;
            default:
                show_usage(argv[0]);
                return EXIT_FAILURE;
        }
    }

    printf("Process Viewer\n");
    printf("================\n");
    list_all_processes();
    
    return EXIT_SUCCESS;
}