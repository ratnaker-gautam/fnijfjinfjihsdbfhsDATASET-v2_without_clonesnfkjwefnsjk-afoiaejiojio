//MISTRAL-7B DATASET v1.0 Category: System process viewer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/sysinfo.h>

#define MAX_PROCS 256
#define NAME_LENGTH 32

typedef struct {
    pid_t pid;
    char name[NAME_LENGTH];
} proc_info;

proc_info procs[MAX_PROCS];
int num_procs = 0;

void print_proc_info(proc_info *proc) {
    printf("%d: %s\n", proc->pid, proc->name);
}

void get_proc_name(pid_t pid, char *name) {
    int status;
    snprintf(name, NAME_LENGTH, "/proc/%d/comm", pid);
    FILE *fp = fopen(name, "r");
    if (fp) {
        fgets(name, NAME_LENGTH, fp);
        name[strcspn(name, "\n")] = '\0';
        fclose(fp);
    }
}

void update_procs() {
    int i;
    for (i = 0; i < num_procs; i++) {
        if (kill(procs[i].pid, 0) == -1) {
            num_procs--;
            i--;
        }
    }
    for (i = num_procs; i < MAX_PROCS; i++) {
        procs[i].pid = waitpid(-1, NULL, WNOHANG);
        if (procs[i].pid > 0) {
            get_proc_name(procs[i].pid, procs[i].name);
            num_procs++;
        }
    }
}

int main() {
    struct sysinfo info;
    sysconf(&info);

    while (1) {
        update_procs();
        for (int i = 0; i < num_procs; i++) {
            print_proc_info(&procs[i]);
        }
        sleep(1);
    }

    return 0;
}