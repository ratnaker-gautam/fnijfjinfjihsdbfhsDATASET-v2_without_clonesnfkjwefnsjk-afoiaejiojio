//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: accurate
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 64

struct command {
    char *name;
    char *args[MAX_ARGS];
};

int main(void) {
    char *cmd_name;
    char *cmd_args[MAX_ARGS];
    int status;

    // Example 1: Running a command
    cmd_name = "ls";
    cmd_args[0] = "-l";
    system(cmd_name, cmd_args);

    // Example 2: Running a command with input
    cmd_name = "cat";
    cmd_args[0] = "-n";
    cmd_args[1] = "file.txt";
    system(cmd_name, cmd_args);

    // Example 3: Running a command with output redirection
    cmd_name = "echo";
    cmd_args[0] = "Hello, world!";
    system(cmd_name, cmd_args);
    system(cmd_name, cmd_args);

    // Example 4: Running a command with input and output redirection
    cmd_name = "cat";
    cmd_args[0] = "-n";
    cmd_args[1] = "file.txt";
    system(cmd_name, cmd_args);
    system(cmd_name, cmd_args);

    // Example 5: Running a command with pipes
    cmd_name = "ls";
    cmd_args[0] = "-l";
    system(cmd_name, cmd_args);
    cmd_name = "grep";
    cmd_args[0] = "-i";
    cmd_args[1] = "file.txt";
    system(cmd_name, cmd_args);

    return 0;
}