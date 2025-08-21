//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define BUFFER_SIZE 256

void to_uppercase(char *data) {
    for (int i = 0; data[i] != '\0'; i++) {
        if (data[i] >= 'a' && data[i] <= 'z') {
            data[i] = data[i] - 'a' + 'A'; // Shape-shifting to uppercase
        }
    }
}

int main() {
    int pipefd[2];
    pid_t cpid;
    char buffer[BUFFER_SIZE];

    if (pipe(pipefd) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    cpid = fork();
    if (cpid == -1) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (cpid == 0) { // Child process
        close(pipefd[1]); // Close unused write end

        // Read data from the pipe
        read(pipefd[0], buffer, BUFFER_SIZE);

        // Perform shape-shifting transformation
        to_uppercase(buffer);
        
        // Send transformed data back to parent through stdout
        printf("Child transformed data: %s\n", buffer);
        
        close(pipefd[0]); // Close read end
        exit(EXIT_SUCCESS);
    } else { // Parent process
        close(pipefd[0]); // Close unused read end

        // Prepare some data
        char input_data[BUFFER_SIZE];
        printf("Enter a string to shape-shift (lowercase to uppercase): ");
        fgets(input_data, BUFFER_SIZE, stdin);
        input_data[strcspn(input_data, "\n")] = 0; // Remove newline

        // Send data to the child process
        write(pipefd[1], input_data, strlen(input_data) + 1);

        close(pipefd[1]); // Close write end

        // Wait for child to finish
        wait(NULL);
        exit(EXIT_SUCCESS);
    }
}