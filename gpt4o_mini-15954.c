//GPT-4o-mini DATASET v1.0 Category: Basic Unix-like Shell ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_INPUT_SIZE 1024
#define MAX_ARG_SIZE 100
#define PROMPT_SIZE 20

void display_shape(const char* shape) {
    if (strcmp(shape, "rectangle") == 0) {
        printf("Shape: Rectangle\n");
        printf("************\n");
        printf("*          *\n");
        printf("*          *\n");
        printf("************\n");
    } else if (strcmp(shape, "triangle") == 0) {
        printf("Shape: Triangle\n");
        printf("     /\\\n");
        printf("    /  \\\n");
        printf("   /____\\\n");
    } else if (strcmp(shape, "circle") == 0) {
        printf("Shape: Circle\n");
        printf("   ****   \n");
        printf(" *      * \n");
        printf("*        *\n");
        printf(" *      * \n");
        printf("   ****   \n");
    } else {
        printf("Unknown shape!\n");
    }
}

void change_shape(char* shape) {
    printf("Enter new shape (rectangle, triangle, circle): ");
    scanf("%s", shape);
}

void execute_command(char* input) {
    char* args[MAX_ARG_SIZE];
    char* token = strtok(input, " \n");
    int i = 0;

    while (token != NULL && i < MAX_ARG_SIZE - 1) {
        args[i++] = token;
        token = strtok(NULL, " \n");
    }
    args[i] = NULL;

    if (i > 0) {
        pid_t pid = fork();
        if (pid == 0) {
            execvp(args[0], args);
            perror("Execution failed");
            exit(EXIT_FAILURE);
        } else if (pid > 0) {
            wait(NULL);
        } else {
            perror("Fork failed");
        }
    }
}

int main() {
    char input[MAX_INPUT_SIZE];
    char shape[PROMPT_SIZE] = "rectangle"; // Default shape

    printf("Welcome to ShapeShell!\n");
    while (1) {
        display_shape(shape);
        printf("ShapeShell> ");
        if (fgets(input, sizeof(input), stdin) == NULL) {
            break;  // Exit on EOF
        }

        if (strcmp(input, "exit\n") == 0) {
            printf("Exiting ShapeShell. Bye!\n");
            break;
        } else if (strncmp(input, "change_shape ", 13) == 0) {
            change_shape(shape);
        } else {
            execute_command(input);
        }
    }
    return 0;
}