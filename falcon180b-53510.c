//Falcon-180B DATASET v1.0 Category: System administration ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <signal.h>

#define MAX_COMMANDS 10
#define BUFFER_SIZE 80

char *commands[MAX_COMMANDS] = {"ls", "cd", "mkdir", "rm", "touch", "mv", "cp", "cat", "pwd", "exit"};
int num_commands = sizeof(commands) / sizeof(commands[0]);

void handle_signal(int signo) {
    printf("\nSignal %d received.\n", signo);
    exit(0);
}

void execute_command(char *input) {
    int i;
    pid_t pid;
    for(i=0; i<num_commands; i++) {
        if(strcmp(input, commands[i]) == 0) {
            switch(i) {
                case 0:
                    system("ls");
                    break;
                case 1:
                    system("pwd");
                    break;
                case 2:
                    printf("Directory to create: ");
                    scanf("%s", input);
                    system("mkdir $input");
                    break;
                case 3:
                    printf("File to remove: ");
                    scanf("%s", input);
                    system("rm $input");
                    break;
                case 4:
                    printf("File to create: ");
                    scanf("%s", input);
                    system("touch $input");
                    break;
                case 5:
                    printf("File to move: ");
                    scanf("%s", input);
                    printf("Destination directory: ");
                    scanf("%s", input);
                    system("mv $input $input");
                    break;
                case 6:
                    printf("File to copy: ");
                    scanf("%s", input);
                    printf("Destination directory: ");
                    scanf("%s", input);
                    system("cp $input $input");
                    break;
                case 7:
                    printf("File to view: ");
                    scanf("%s", input);
                    system("cat $input");
                    break;
                case 8:
                    system("pwd");
                    break;
                case 9:
                    exit(0);
                    break;
                default:
                    printf("Invalid command.\n");
                    break;
            }
        }
    }
}

int main() {
    int fd;
    struct termios oldtio, newtio;
    char input[BUFFER_SIZE];
    fd = open("/dev/tty", O_RDWR);

    if(fd == -1) {
        perror("open");
        exit(1);
    }

    if(tcgetattr(fd, &oldtio) == -1) {
        perror("tcgetattr");
        exit(1);
    }

    newtio = oldtio;
    newtio.c_lflag &= ~ICANON;
    newtio.c_lflag &= ~ECHO;
    newtio.c_cc[VTIME] = 0;
    newtio.c_cc[VMIN] = 1;

    if(tcsetattr(fd, TCSANOW, &newtio) == -1) {
        perror("tcsetattr");
        exit(1);
    }

    signal(SIGINT, handle_signal);

    while(1) {
        memset(input, 0, BUFFER_SIZE);
        read(fd, input, BUFFER_SIZE);
        execute_command(input);
    }

    return 0;
}