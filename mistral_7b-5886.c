//MISTRAL-7B DATASET v1.0 Category: CPU usage monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <sys/time.h>
#include <signal.h>
#include <sys/wait.h>
#include <sys/resource.h>

#define USAGE_FILE "/proc/self/stat"
#define PID_OFFSET 20
#define COMMAND_SIZE 1024
#define STATE_OFFSET 14
#define TTY_NAME_SIZE 16

typedef struct {
    char comm[COMMAND_SIZE];
    int state;
    char tty_name[TTY_NAME_SIZE];
} task;

task current;
int old_state = -1;
int counter = 0;

void sig_handler(int signal) {
    if (signal != SIGCHLD) {
        return;
    }

    waitpid(WNOHANG, NULL, WNOHANG);
    read_process_info();
}

void read_process_info() {
    int fd = open(USAGE_FILE, O_RDONLY);

    if (fd < 0) {
        perror("Error opening file");
        exit(1);
    }

    char buf[256];
    lseek(fd, 0, 0);
    read(fd, buf, sizeof(buf));
    close(fd);

    sscanf(buf, "%*s%*d%s%d%s", current.comm, &current.state, current.tty_name);

    if (old_state == current.state) {
        counter++;
    } else {
        printf("Process %s changed state from %d to %d, %d CPU usage iterations detected\n", current.comm, old_state, current.state, counter);
        counter = 0;
    }

    old_state = current.state;
}

int main() {
    signal(SIGCHLD, sig_handler);
    read_process_info();

    while (1) {
        sleep(1);
    }

    return 0;
}