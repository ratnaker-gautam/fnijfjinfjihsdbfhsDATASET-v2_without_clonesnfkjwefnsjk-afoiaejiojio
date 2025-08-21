//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>
#include <sys/wait.h>

#define MAX_LINE_LEN 1000

// Function to print error message and exit
void error(char *msg) {
    perror(msg);
    exit(1);
}

// Function to print process information
void print_process_info(struct dirent *entry) {
    char path[MAX_LINE_LEN];
    snprintf(path, MAX_LINE_LEN, "/proc/%s", entry->d_name);
    FILE *fp = fopen(path, "r");
    if (fp == NULL) {
        printf("Error: unable to open %s\n", path);
        return;
    }
    char line[MAX_LINE_LEN];
    while (fgets(line, MAX_LINE_LEN, fp)!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            char *name = strtok(line, " ");
            printf("Process name: %s\n", name);
        } else if (strstr(line, "State:")!= NULL) {
            char *state = strtok(line, " ");
            printf("Process state: %s\n", state);
        } else if (strstr(line, "Pid:")!= NULL) {
            char *pid_str = strtok(line, " ");
            int pid = atoi(pid_str);
            printf("Process ID: %d\n", pid);
        }
    }
    fclose(fp);
}

// Function to print usage message and exit
void print_usage(char *prog_name) {
    printf("Usage: %s [OPTIONS]\n", prog_name);
    printf("Options:\n");
    printf("-h: print this help message\n");
    printf("-p PID: print process information for the given PID\n");
    printf("-a: print process information for all running processes\n");
    exit(0);
}

int main(int argc, char *argv[]) {
    int opt;
    while ((opt = getopt(argc, argv, "hp:a"))!= -1) {
        switch (opt) {
            case 'h':
                print_usage(argv[0]);
                break;
            case 'p':
                print_process_info(argv[optind]);
                break;
            case 'a':
                DIR *dp = opendir("/proc");
                if (dp == NULL) {
                    error("Unable to open /proc directory");
                }
                struct dirent *entry;
                while ((entry = readdir(dp))!= NULL) {
                    if (entry->d_type == DT_DIR) {
                        print_process_info(entry);
                    }
                }
                closedir(dp);
                break;
            default:
                error("Invalid option");
        }
    }
    return 0;
}