//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <dirent.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 1024

typedef struct {
    pid_t pid;
    char name[16];
    int status;
} process_t;

process_t processes[MAX_PROCESSES];

void init_processes() {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = -1;
        processes[i].status = 0;
        strcpy(processes[i].name, "");
    }
}

void update_processes() {
    DIR *d;
    struct dirent *dir;
    char path[1024];

    d = opendir("/proc");

    if (d!= NULL) {
        while ((dir = readdir(d))!= NULL) {
            if (dir->d_type == DT_DIR) {
                snprintf(path, sizeof(path), "/proc/%s/stat", dir->d_name);
                int fd = open(path, O_RDONLY);
                if (fd >= 0) {
                    char buf[1024];
                    ssize_t bytes_read = read(fd, buf, sizeof(buf));
                    close(fd);

                    if (bytes_read > 0) {
                        char *token = strtok(buf, " ");
                        while (token!= NULL) {
                            if (strcmp(token, "(pid)") == 0) {
                                token = strtok(NULL, " ");
                                int pid = atoi(token);
                                for (int i = 0; i < MAX_PROCESSES; i++) {
                                    if (processes[i].pid == pid) {
                                        strcpy(processes[i].name, dir->d_name);
                                    }
                                }
                            }
                            token = strtok(NULL, " ");
                        }
                    }
                }
            }
        }
        closedir(d);
    }
}

void print_processes() {
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid!= -1) {
            printf("%s (%d)\n", processes[i].name, processes[i].pid);
        }
    }
}

int main() {
    init_processes();

    while (1) {
        update_processes();
        print_processes();
        sleep(1);
    }

    return 0;
}