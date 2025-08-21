//Falcon-180B DATASET v1.0 Category: System administration ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_LINE_SIZE 1024
#define MAX_COMMAND_LENGTH 1024

int main() {
    char input_line[MAX_LINE_SIZE];
    char command[MAX_COMMAND_LENGTH];
    FILE *input_file;
    pid_t child_pid;
    int status;

    input_file = fopen("/dev/tty", "r");

    if (input_file == NULL) {
        printf("Error: Could not open input file.\n");
        exit(1);
    }

    while (fgets(input_line, MAX_LINE_SIZE, input_file)!= NULL) {
        strncpy(command, input_line, MAX_COMMAND_LENGTH);
        command[strcspn(command, "\n")] = '\0';

        child_pid = fork();

        if (child_pid == -1) {
            printf("Error: Fork failed.\n");
            exit(1);
        } else if (child_pid == 0) {
            if (system(command) == -1) {
                printf("Error: System call failed.\n");
                exit(1);
            }

            exit(0);
        } else {
            waitpid(child_pid, &status, 0);
        }
    }

    fclose(input_file);
    return 0;
}