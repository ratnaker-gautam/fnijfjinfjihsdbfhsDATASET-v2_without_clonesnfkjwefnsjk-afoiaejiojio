//Falcon2-11B DATASET v1.0 Category: Temperature monitor ; Style: high level of detail
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <string.h>
#include <signal.h>

#define MAX_TEMP_VALUE 10000

int main()
{
    pid_t pid = fork();
    
    if (pid < 0) 
    {
        printf("Error: fork failed\n");
        return -1;
    }
    else if (pid == 0) 
    {
        while(1) 
        {
            int fd = open("/sys/class/thermal/thermal_zone0/temp", O_RDONLY);
            if (fd == -1) 
            {
                printf("Error: Cannot open file\n");
                return -1;
            }
            char buf[10];
            if (read(fd, buf, 10) == -1) 
            {
                printf("Error: Cannot read file\n");
                return -1;
            }
            close(fd);
            printf("Temperature: %s C\n", buf);
            usleep(1000000);
        }
    }
    else 
    {
        while(1) 
        {
            int status;
            int child_pid = waitpid(pid, &status, WNOHANG);
            if (child_pid == 0) 
            {
                printf("Child process exited with code %d\n", WEXITSTATUS(status));
                break;
            }
            else if (WIFEXITED(status)) 
            {
                printf("Child process exited normally with code %d\n", WEXITSTATUS(status));
                break;
            }
            else if (WIFSIGNALED(status)) 
            {
                printf("Child process terminated by signal %d\n", WTERMSIG(status));
                break;
            }
        }
        printf("Parent process exiting normally\n");
        return 0;
    }
}