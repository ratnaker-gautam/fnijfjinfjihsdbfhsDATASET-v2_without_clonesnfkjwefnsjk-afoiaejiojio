//MISTRAL-7B DATASET v1.0 Category: System process viewer ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/sysinfo.h>

#define PROC_NAME_LEN 64
#define PID_LEN 10
#define BUF_SIZE 4096

typedef struct {
    pid_t pid;
    char name[PROC_NAME_LEN];
} proc_t;

void print_happy_message() {
    printf("\033[1;32m===============================\n");
    printf("\033[1;32m Welcome to the Happy Process Viewer!\n");
    printf("\033[1;32m===============================\n");
}

void print_proc_info(proc_t *proc) {
    printf("\033[1;34m PID: %-*d  Name: %s\n", PID_LEN, proc->pid, proc->name);
}

int get_proc_name(pid_t pid, char *name) {
    char cmd[BUF_SIZE];
    FILE *fp;
    int ret = -1;

    snprintf(cmd, BUF_SIZE, "readlink /proc/%d/exe", pid);
    fp = popen(cmd, "r");

    if (fp != NULL) {
        fgets(name, PROC_NAME_LEN, fp);
        name[strcspn(name, "\n")] = '\0';
        ret = 0;
        pclose(fp);
    }

    return ret;
}

void print_processes() {
    int status;
    pid_t pid;
    proc_t proc;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        if (get_proc_name(pid, proc.name) == 0) {
            print_proc_info(&proc);
        }
    }
}

void sig_int_handler(int signal) {
    printf("\033[1;31mExiting the Happy Process Viewer...\n");
    exit(0);
}

int main() {
    signal(SIGINT, sig_int_handler);
    print_happy_message();

    while (1) {
        print_processes();
        sleep(1);
    }

    return 0;
}