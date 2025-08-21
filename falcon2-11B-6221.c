//Falcon2-11B DATASET v1.0 Category: System event logger ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <time.h>
#include <signal.h>
#include <errno.h>
#include <string.h>
#include <sys/wait.h>
#include <dirent.h>
#include <sys/utsname.h>

int main()
{
    struct rlimit rlim;
    getrlimit(RLIMIT_NOFILE, &rlim);
    rlim.rlim_cur = 10000;
    setrlimit(RLIMIT_NOFILE, &rlim);

    // Open log file
    char *log_file = "/var/log/syslog";
    int fd = open(log_file, O_RDWR | O_CREAT, S_IRUSR | S_IWUSR);
    if (fd == -1) {
        perror("open");
        exit(1);
    }

    int pipefd[2];
    pipe(pipefd);

    int pid = fork();
    if (pid == 0) {
        // Child process
        close(pipefd[1]);
        dup2(pipefd[0], STDOUT_FILENO);
        close(pipefd[0]);

        execvp("tail", "tail");
    } else if (pid > 0) {
        // Parent process
        close(pipefd[0]);
        dup2(pipefd[1], STDIN_FILENO);
        close(pipefd[1]);

        waitpid(pid, NULL, 0);
    } else {
        perror("fork");
        exit(1);
    }

    // Write to log file
    while (1) {
        char buffer[1024];
        fgets(buffer, sizeof(buffer), stdin);
        if (buffer[0] == '\n') {
            buffer[0] = '\0';
            if (write(fd, buffer, strlen(buffer)) == -1) {
                perror("write");
                exit(1);
            }
        }
    }

    close(fd);
    return 0;
}