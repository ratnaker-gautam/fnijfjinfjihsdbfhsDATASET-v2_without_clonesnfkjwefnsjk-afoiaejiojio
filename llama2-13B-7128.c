//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

#define MAX_CMD_LEN 1024
#define MAX_ARGS 64

struct command {
    char *name;
    char *args[MAX_ARGS];
};

int main(void) {
    char *cmd_line;
    char *token;
    struct command *cmd;

    // Example 1: Display all running processes
    printf("Running processes:\n");
    cmd_line = "ps -ef";
    system(cmd_line);

    // Example 2: Kill all zombie processes
    printf("Zombie processes:\n");
    cmd_line = "ps -ef | grep 'Zombie'";
    system(cmd_line);

    // Example 3: Create a new user
    printf("Creating new user 'john'...\n");
    cmd_line = "useradd -m -s /bin/bash john";
    system(cmd_line);

    // Example 4: Change the ownership of a file
    printf("Changing ownership of 'example.txt' to 'john'...\n");
    cmd_line = "chown john example.txt";
    system(cmd_line);

    // Example 5: Set the permissions of a directory
    printf("Setting permissions of '/home/john'...\n");
    cmd_line = "chmod 755 /home/john";
    system(cmd_line);

    // Example 6: Create a symbolic link
    printf("Creating symbolic link 'link' to '/home/john/example.txt'...\n");
    cmd_line = "ln -s /home/john/example.txt link";
    system(cmd_line);

    return 0;
}