//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <errno.h>

typedef struct _Process {
    pid_t pid;
    char *name;
    char *cmdline;
    int status;
    struct _Process *next;
} Process;

typedef struct _ProcessList {
    int count;
    Process *head;
    Process *tail;
} ProcessList;

ProcessList *process_list = NULL;

void add_process(pid_t pid, char *name, char *cmdline) {
    Process *process = malloc(sizeof(Process));
    process->pid = pid;
    process->name = strdup(name);
    process->cmdline = strdup(cmdline);
    process->status = -1;
    process->next = NULL;

    if (process_list == NULL) {
        process_list = malloc(sizeof(ProcessList));
        process_list->count = 0;
        process_list->head = NULL;
        process_list->tail = NULL;
    }

    if (process_list->count == 0) {
        process_list->head = process;
    } else {
        process_list->tail->next = process;
    }
    process_list->tail = process;
    process_list->count++;
}

void remove_process(Process *process) {
    if (process_list->count == 0) {
        return;
    }

    if (process == process_list->head) {
        process_list->head = process->next;
        if (process_list->count == 1) {
            process_list->tail = NULL;
        }
    } else {
        Process *prev = process_list->head;
        while (prev->next != process) {
            prev = prev->next;
        }
        prev->next = process->next;
        if (process == process_list->tail) {
            process_list->tail = prev;
        }
    }
    process_list->count--;
    free(process->name);
    free(process->cmdline);
    free(process);
}

void update_process_status(Process *process) {
    int status;
    pid_t pid = waitpid(process->pid, &status, WNOHANG);
    if (pid == process->pid) {
        process->status = status;
        remove_process(process);
    }
}

void print_process_list() {
    printf("%-5s %-20s %-5s %-s\n", "PID", "NAME", "STATUS", "CMDLINE");
    Process *process = process_list->head;
    while (process != NULL) {
        char *status = process->status == -1 ? "RUNNING" : "TERMINATED";
        printf("%-5d %-20s %-5s %-s\n", process->pid, process->name, status, process->cmdline);
        process = process->next;
    }
}

int main(int argc, char *argv[]) {
    int fd;
    char buf[1024];

    fd = open("/proc/", O_RDONLY | O_DIRECTORY);
    if (fd == -1) {
        perror("open");
        return 1;
    }

    while (read(fd, buf, sizeof(buf)) > 0) {
        char *pid = strtok(buf, " ");
        char *name = strtok(NULL, " ");
        char *cmdline = strtok(NULL, " ");

        if (pid != NULL && name != NULL && cmdline != NULL) {
            add_process(atoi(pid), name, cmdline);
        }
    }

    close(fd);

    while (process_list->count > 0) {
        update_process_status(process_list->head);
        print_process_list();
        sleep(1);
    }

    return 0;
}