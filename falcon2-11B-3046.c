//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

int getpid() {
    return (int) getpid();
}

int getppid() {
    return (int) getppid();
}

int getpgrp() {
    return (int) getpgrp();
}

int getpgrp_session() {
    return (int) getpgrp_session();
}

int getpgrp_pid() {
    return (int) getpgrp_pid();
}

void print_processes() {
    pid_t pid = getpid();

    printf("Current Process: %d\n", pid);

    while (1) {
        pid_t ppid = getppid();

        if (ppid == 1) {
            break;
        }

        printf("Parent Process: %d\n", ppid);

        while (1) {
            pid_t pgrp = getpgrp();

            if (pgrp == 1) {
                break;
            }

            pid_t session = getpgrp_session();

            if (session == 1) {
                break;
            }

            pid_t ppid_pgrp = getpgrp_pid();

            if (ppid_pgrp == ppid) {
                break;
            }

            printf("Process Group: %d\n", pgrp);
            printf("Session: %d\n", session);

            if (session == 1) {
                break;
            }

            printf("Parent Process Group: %d\n", ppid_pgrp);
            printf("Parent Session: %d\n", getpgrp_session(ppid_pgrp));

            if (getpgrp_session(ppid_pgrp) == 1) {
                break;
            }

            printf("Parent Process Group Session: %d\n", getpgrp_pid(ppid_pgrp));
            printf("Parent Process Group Session: %d\n", getpgrp_session(getpgrp_pid(ppid_pgrp)));

            if (getpgrp_session(getpgrp_pid(ppid_pgrp)) == 1) {
                break;
            }
        }
    }
}

int main() {
    print_processes();
    return 0;
}