//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_INPUT_SIZE 1024
#define MAX_CMD_SIZE 100
#define MAX_ARG_SIZE 10

void print_welcome_message() {
    printf("Welcome to the Verona Shell!\n");
    printf("Where commands dance like Romeo & Juliet, yet tragedy awaits in every incorrect input...\n");
}

void process_command(char *input) {
    char *args[MAX_ARG_SIZE];
    char *command = strtok(input, " \n");
    
    for (int i = 0; i < MAX_ARG_SIZE; i++) {
        args[i] = strtok(NULL, " \n");
        if (args[i] == NULL) {
            break;
        }
    }

    if (command == NULL) {
        printf("Alas! Silence echoes in the hall of Verona...\n");
        return;
    }

    if (strcmp(command, "exit") == 0) {
        printf("Oh, fair Verona, I must bid thee farewell...\n");
        exit(0);
    }
    
    int pid = fork();
    if (pid == -1) {
        perror("A plague o' both your houses! Fork failed...\n");
        return;
    }

    if (pid == 0) {  // Child process
        if (execvp(command, args) == -1) {
            printf("Oh, woe! '%s' is but a fleeting shadow in Verona's night...\n", command);
            exit(EXIT_FAILURE);
        }
    } else {  // Parent process
        wait(NULL);
    }
}

int main() {
    char input[MAX_INPUT_SIZE];

    print_welcome_message();

    while (1) {
        printf("VeronaShell> ");
        if (fgets(input, MAX_INPUT_SIZE, stdin) == NULL) {
            printf("Alas! The silence grows thicker...\n");
            continue;
        }
        
        // Process the command in the input
        process_command(input);
    }

    return 0;
}