//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_INPUT_SIZE 1024
#define MAX_NUM_ARGS 100

void greet() {
    printf("Ah, my dear traveler, welcome to your shell of dreams!\n");
    printf("Here you may cast your commands into the vastness of this shell\n");
    printf("And with each command, may you find joy and knowledge.\n");
}

void farewell() {
    printf("Alas, we must part... but remember,\n");
    printf("Every command leaves a trace, just like a sweet memory.\n");
}

void parse_input(char* input, char** args) {
    while (*input != '\0') {
        while (*input == ' ') {
            *input++ = '\0';  // Replace space with null terminator.
        }
        *args++ = input;     // Assign pointer to current position.
        while (*input != '\0' && *input != ' ') {
            input++;          // Move to end of this command.
        }
    }
    *args = NULL;            // Null-terminate the args array.
}

void execute_command(char** args) {
    pid_t pid, wpid;
    int status;

    if ((pid = fork()) == -1) {
        perror("fork");
    } else if (pid == 0) {
        // This is the child process
        if (execvp(args[0], args) == -1) {
            perror("exec");
        }
        exit(EXIT_FAILURE); // If exec fails, exit child.
    } else {
        // This is the parent process
        do {
            wpid = waitpid(pid, &status, WNOHANG); // Wait for the child to finish.
        } while (wpid == 0); 
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char* args[MAX_NUM_ARGS];

    greet();

    while (1) {
        printf("💖~$ ");
        if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
            perror("fgets");
            continue; // Handle error with reading input.
        }

        // Remove trailing newline character, if it exists
        input[strcspn(input, "\n")] = 0;

        if (strcmp(input, "exit") == 0) {
            farewell();
            break; // Exit the shell.
        }

        parse_input(input, args);

        if (args[0] != NULL) { // Avoid execution of empty command.
            execute_command(args);
        } else {
            printf("Ah, but what shall we do with silence, my love?\n");
        }
    }

    return 0;
}