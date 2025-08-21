//Falcon-180B DATASET v1.0 Category: Automated Fortune Teller ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <termios.h>
#include <errno.h>
#include <signal.h>
#include <sys/stat.h>
#include <sys/types.h>

#define TRUE 1
#define FALSE 0
#define MAX_LINE 256
#define MAX_HIST 10
#define MAX_CMD 32
#define MAX_STR 1024
#define PROMPT "fortune> "

char *history[MAX_HIST];
int hist_pos = 0;

int main(int argc, char *argv[]) {
    char line[MAX_LINE];
    char *cmd;
    pid_t pid;
    int status;
    int i;
    int fd;
    struct termios oldtio, newtio;

    tcsetattr(0, TCSANOW, &oldtio);

    setbuf(stdout, NULL);
    setbuf(stdin, NULL);

    signal(SIGINT, SIG_IGN);
    signal(SIGQUIT, SIG_IGN);
    signal(SIGTSTP, SIG_IGN);
    signal(SIGTTIN, SIG_IGN);
    signal(SIGTTOU, SIG_IGN);

    printf("Welcome to the Linus Torvalds Fortune Teller!\n");
    printf("Type 'help' for a list of commands.\n");

    while (TRUE) {
        fgets(line, MAX_LINE, stdin);

        cmd = strtok(line, " ");

        if (cmd == NULL) {
            continue;
        }

        if (strcmp(cmd, "exit") == 0) {
            break;
        } else if (strcmp(cmd, "help") == 0) {
            printf("Commands:\n");
            printf("  help - Display this list of commands.\n");
            printf("  exit - Exit the program.\n");
        } else if (strcmp(cmd, "fortune") == 0) {
            if (argc == 2) {
                printf("You must specify a fortune file.\n");
            } else {
                pid = fork();

                if (pid == 0) {
                    dup2(0, 0);
                    dup2(1, 1);

                    execlp("fortune", "fortune", argv[1], NULL);
                    perror("execlp");
                    exit(1);
                }

                waitpid(pid, &status, 0);
            }
        } else {
            printf("Invalid command.\n");
        }
    }

    tcsetattr(0, TCSANOW, &oldtio);

    return 0;
}