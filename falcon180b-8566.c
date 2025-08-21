//Falcon-180B DATASET v1.0 Category: System administration ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <dirent.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10
#define PATH_MAX 4096

char *program_name;

void print_help(void) {
    printf("Usage: %s [options] [command]\n", program_name);
    printf("Options:\n");
    printf("  -h  Display this help message\n");
    printf("  -v  Display verbose output\n");
    printf("  -d  Run in daemon mode\n");
}

int main(int argc, char **argv) {
    int opt, daemon = 0;
    while ((opt = getopt(argc, argv, "hvd"))!= -1) {
        switch (opt) {
            case 'h':
                print_help();
                return 0;
            case 'v':
                // TODO: Implement verbose output
                break;
            case 'd':
                daemon = 1;
                break;
            default:
                printf("Invalid option: -%c\n", optopt);
                return 1;
        }
    }

    if (optind >= argc) {
        printf("Command is required\n");
        return 1;
    }

    char command[MAX_COMMAND_LENGTH];
    strcpy(command, argv[optind]);

    pid_t pid;
    if (daemon) {
        pid = fork();
        if (pid < 0) {
            printf("Failed to fork\n");
            return 1;
        } else if (pid > 0) {
            exit(0);
        }
        setsid();
    }

    pid_t child_pid = fork();
    if (child_pid < 0) {
        printf("Failed to fork\n");
        return 1;
    } else if (child_pid > 0) {
        int status;
        waitpid(child_pid, &status, 0);
        return WEXITSTATUS(status);
    }

    char *argv_copy[MAX_ARGUMENTS];
    int argc_copy = 0;
    char *token = strtok(command, " ");
    while (token!= NULL) {
        argv_copy[argc_copy++] = token;
        token = strtok(NULL, " ");
    }
    argv_copy[argc_copy] = NULL;

    execvp(argv_copy[0], argv_copy);

    printf("Failed to execute command\n");
    return 1;
}