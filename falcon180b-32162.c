//Falcon-180B DATASET v1.0 Category: System administration ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/ptrace.h>
#include <errno.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGUMENTS 10

typedef struct {
    pid_t pid;
    char **args;
    int num_args;
} process_t;

void print_usage(char *prog_name) {
    fprintf(stderr, "Usage: %s <command> [arguments]\n", prog_name);
}

int launch_process(process_t *proc, char *command, char **args) {
    pid_t child_pid;
    int status;
    if ((child_pid = fork()) == -1) {
        perror("fork");
        return 1;
    } else if (child_pid == 0) {
        if (execvp(command, args) == -1) {
            perror("execvp");
            exit(1);
        }
    } else {
        waitpid(child_pid, &status, 0);
    }
    return 0;
}

int attach_process(process_t *proc, pid_t target_pid) {
    int status;
    if (ptrace(PTRACE_ATTACH, target_pid, NULL, NULL)!= 0) {
        perror("ptrace(PTRACE_ATTACH)");
        return 1;
    }
    waitpid(target_pid, &status, WUNTRACED);
    return 0;
}

int detach_process(process_t *proc) {
    if (ptrace(PTRACE_DETACH, proc->pid, NULL, NULL)!= 0) {
        perror("ptrace(PTRACE_DETACH)");
        return 1;
    }
    return 0;
}

int kill_process(process_t *proc) {
    if (kill(proc->pid, SIGKILL)!= 0) {
        perror("kill");
        return 1;
    }
    return 0;
}

int main(int argc, char **argv) {
    process_t proc;
    char command[MAX_COMMAND_LENGTH];
    char *args[MAX_ARGUMENTS];
    int num_args = 0;
    int opt;
    while ((opt = getopt(argc, argv, "c:"))!= -1) {
        switch (opt) {
            case 'c':
                strcpy(command, optarg);
                break;
            default:
                print_usage(argv[0]);
                return 1;
        }
    }
    if (optind < argc) {
        while (optind < argc) {
            if (num_args >= MAX_ARGUMENTS) {
                fprintf(stderr, "Too many arguments\n");
                return 1;
            }
            args[num_args++] = argv[optind++];
        }
    } else {
        fprintf(stderr, "No command specified\n");
        return 1;
    }
    proc.pid = fork();
    if (proc.pid == -1) {
        perror("fork");
        return 1;
    } else if (proc.pid == 0) {
        if (launch_process(&proc, command, args)!= 0) {
            return 1;
        }
    } else {
        if (attach_process(&proc, proc.pid)!= 0) {
            return 1;
        }
        while (1) {
            int status;
            waitpid(proc.pid, &status, WUNTRACED);
            if (WIFSTOPPED(status)) {
                int signal_number;
                ptrace(PTRACE_GETSIGINFO, proc.pid, NULL, &signal_number);
                if (signal_number == SIGTRAP) {
                    printf("Process stopped on signal %d\n", signal_number);
                } else {
                    printf("Process stopped on unknown signal %d\n", signal_number);
                }
            } else if (WIFEXITED(status)) {
                printf("Process exited with status %d\n", WEXITSTATUS(status));
                detach_process(&proc);
                break;
            } else {
                fprintf(stderr, "Unexpected waitpid status: %d\n", status);
                detach_process(&proc);
                break;
            }
        }
    }
    return 0;
}