//Falcon2-11B DATASET v1.0 Category: System process viewer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>

void display_process_info(int pid, pid_t *ppid, int status)
{
    char buf[512];
    pid_t ppid_pid = ppid[0];
    pid_t ppid_ppid = ppid[1];

    if (pid == ppid_pid)
    {
        printf("Parent PID: %d\n", ppid_pid);
    }
    else
    {
        printf("Child PID: %d\n", pid);
    }

    if (status == 0)
    {
        printf("Process exited normally.\n");
    }
    else if (WIFSIGNALED(status))
    {
        printf("Process terminated by signal %d.\n", WTERMSIG(status));
    }
    else
    {
        printf("Process terminated by other means.\n");
    }

    if (ppid_pid!= ppid_ppid)
    {
        display_process_info(ppid_pid, ppid, WEXITSTATUS(status));
    }
}

int main(int argc, char **argv)
{
    int pid;
    int status;
    pid_t ppid[2];

    pid = fork();

    if (pid == 0)
    {
        // Child process
        printf("Child process running.\n");
        sleep(1);
        printf("Child process exiting.\n");
        exit(0);
    }
    else if (pid > 0)
    {
        // Parent process
        printf("Parent process running.\n");
        pid = waitpid(pid, &status, 0);
        display_process_info(pid, ppid, status);
    }
    else
    {
        printf("Fork failed.\n");
        exit(1);
    }

    return 0;
}