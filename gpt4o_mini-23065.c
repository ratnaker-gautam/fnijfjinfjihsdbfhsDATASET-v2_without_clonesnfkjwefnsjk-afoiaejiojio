//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define BUFFER_SIZE 100

void drawCircle() {
    printf("   ****   \n");
    printf(" *      * \n");
    printf("*        *\n");
    printf(" *      * \n");
    printf("   ****   \n");
}

void drawSquare() {
    printf("**********\n");
    printf("*        *\n");
    printf("*        *\n");
    printf("*        *\n");
    printf("**********\n");
}

void drawTriangle() {
    printf("    *    \n");
    printf("   ***   \n");
    printf("  *****  \n");
    printf(" *********\n");
    printf("***********\n");
}

void childProcess(int writePipe, int readPipe) {
    char buffer[BUFFER_SIZE];
    close(writePipe); // Close unused write end

    // Read the shape type from the parent
    while (read(readPipe, buffer, BUFFER_SIZE) > 0) {
        printf("Child received shape: %s\n", buffer);

        // Respond back with a message based on the shape
        if (strcmp(buffer, "circle") == 0) {
            write(writePipe, "It’s a Circle!", strlen("It’s a Circle!") + 1);
            drawCircle();
        } else if (strcmp(buffer, "square") == 0) {
            write(writePipe, "It’s a Square!", strlen("It’s a Square!") + 1);
            drawSquare();
        } else if (strcmp(buffer, "triangle") == 0) {
            write(writePipe, "It’s a Triangle!", strlen("It’s a Triangle!") + 1);
            drawTriangle();
        } else {
            write(writePipe, "Unknown shape!", strlen("Unknown shape!") + 1);
        }
    }
    close(readPipe);
    exit(0);
}

void parentProcess(int writePipe, int readPipe) {
    char *shapes[] = {"circle", "square", "triangle", "exit"};
    close(readPipe); // Close unused read end

    for (int i = 0; i < 4; i++) {
        printf("Parent sending shape: %s\n", shapes[i]);
        write(writePipe, shapes[i], strlen(shapes[i]) + 1);
        sleep(1);

        char response[BUFFER_SIZE];
        read(readPipe, response, BUFFER_SIZE);
        printf("Parent received response: %s\n\n", response);
    }

    close(writePipe);
    wait(NULL); // Wait for child process to finish
}

int main() {
    int pipe1[2]; // Pipe from parent to child
    int pipe2[2]; // Pipe from child to parent

    // Create pipes
    pipe(pipe1);
    pipe(pipe2);

    // Fork to create child process
    pid_t pid = fork();

    if (pid == 0) {
        // Child process
        close(pipe1[1]); // Close unused write end of first pipe
        close(pipe2[0]); // Close unused read end of second pipe
        childProcess(pipe2[1], pipe1[0]); // Pass piped file descriptors to child
    } else {
        // Parent process
        close(pipe1[0]); // Close unused read end of first pipe
        close(pipe2[1]); // Close unused write end of second pipe
        parentProcess(pipe1[1], pipe2[0]); // Pass piped file descriptors to parent
    }

    return 0;
}