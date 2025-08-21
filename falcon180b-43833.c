//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>

#define MAX_PROC_NAME_LEN 20
#define MAX_PROC_ID_LEN 10

typedef struct {
    pid_t pid;
    char name[MAX_PROC_NAME_LEN];
    char id[MAX_PROC_ID_LEN];
} PROC_INFO;

void sigint_handler(int signum) {
    printf("\nExiting program...\n");
    exit(0);
}

void print_proc_info(PROC_INFO *proc) {
    printf("PID: %d\n", proc->pid);
    printf("Name: %s\n", proc->name);
    printf("ID: %s\n\n", proc->id);
}

int main() {
    signal(SIGINT, sigint_handler);
    PROC_INFO proc_info;
    FILE *proc_file;
    char proc_path[100];
    char proc_name[MAX_PROC_NAME_LEN];
    char proc_id[MAX_PROC_ID_LEN];
    int i, j;

    for (i = 1; i <= 1000; i++) {
        sprintf(proc_path, "/proc/%d", i);
        proc_file = fopen(proc_path, "r");
        if (proc_file!= NULL) {
            fgets(proc_name, MAX_PROC_NAME_LEN, proc_file);
            fgets(proc_id, MAX_PROC_ID_LEN, proc_file);
            fclose(proc_file);
            strcpy(proc_info.name, proc_name);
            strcpy(proc_info.id, proc_id);
            proc_info.pid = i;
            print_proc_info(&proc_info);
        }
    }

    return 0;
}