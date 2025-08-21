//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

typedef struct proc {
    int pid;
    char *name;
    char *state;
    char *ppid;
    char *tty;
    char *time;
    char *command;
} proc;

int main() {
    int i, j, k, fd, len;
    char *buf, *p;
    proc **ptab;

    fd = open("/proc", O_RDONLY);
    if (fd < 0) {
        perror("open");
        return 1;
    }

    len = 1024;
    buf = malloc(len);
    if (buf == NULL) {
        perror("malloc");
        return 1;
    }

    if (read(fd, buf, len) < 0) {
        perror("read");
        return 1;
    }

    p = buf;
    k = 0;
    while (*p) {
        if (*p == '\n')
            k++;
        p++;
    }

    ptab = malloc(sizeof(proc *) * k);
    if (ptab == NULL) {
        perror("malloc");
        return 1;
    }

    p = buf;
    i = 0;
    while (*p) {
        ptab[i] = malloc(sizeof(proc));
        if (ptab[i] == NULL) {
            perror("malloc");
            return 1;
        }
        ptab[i]->pid = atoi(p);
        p += strlen(p) + 1;
        ptab[i]->name = p;
        p += strlen(p) + 1;
        ptab[i]->state = p;
        p += strlen(p) + 1;
        ptab[i]->ppid = p;
        p += strlen(p) + 1;
        ptab[i]->tty = p;
        p += strlen(p) + 1;
        ptab[i]->time = p;
        p += strlen(p) + 1;
        ptab[i]->command = p;
        p += strlen(p) + 1;
        i++;
    }

    printf("%-5s %-16s %-5s %-5s %-5s %-8s %-16s\n", "PID", "NAME", "STATE", "PPID", "TTY", "TIME", "COMMAND");
    for (i = 0; i < k; i++) {
        printf("%-5d %-16s %-5s %-5s %-5s %-8s %-16s\n", ptab[i]->pid, ptab[i]->name, ptab[i]->state, ptab[i]->ppid, ptab[i]->tty, ptab[i]->time, ptab[i]->command);
    }

    for (i = 0; i < k; i++) {
        free(ptab[i]);
    }
    free(ptab);
    free(buf);
    close(fd);

    return 0;
}