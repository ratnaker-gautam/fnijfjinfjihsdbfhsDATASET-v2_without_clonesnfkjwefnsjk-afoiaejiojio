//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/ioctl.h>
#include <sys/wait.h>
#include <time.h>

#define PROC_SELF_STAT 42

int main() {
    pid_t pid;
    pid_t child_pid;
    FILE *fp;
    char buf[1024];
    int status;
    int devnull = open("/dev/null", O_RDWR);
    if (devnull == -1) {
        perror("open");
        exit(1);
    }
    pid = fork();
    if (pid == -1) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        close(devnull);
        while (1) {
            sleep(5);
            snprintf(buf, sizeof(buf), "top -b -n1 | grep \"Cpu(s)\"");
            fp = popen(buf, "r");
            if (fp == NULL) {
                perror("popen");
                exit(1);
            }
            fgets(buf, sizeof(buf), fp);
            pclose(fp);
            sscanf(buf, "%*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %d", &child_pid);
            kill(child_pid, SIGKILL);
        }
    } else {
        close(devnull);
        while (1) {
            sleep(10);
            snprintf(buf, sizeof(buf), "top -b -n1 | grep \"Cpu(s)\"");
            fp = popen(buf, "r");
            if (fp == NULL) {
                perror("popen");
                exit(1);
            }
            fgets(buf, sizeof(buf), fp);
            pclose(fp);
            sscanf(buf, "%*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %*s %d", &child_pid);
            waitpid(child_pid, &status, WNOHANG);
        }
    }
    return 0;
}