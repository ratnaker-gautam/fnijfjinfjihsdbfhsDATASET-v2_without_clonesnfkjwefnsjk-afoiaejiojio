//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define BUFFER_SIZE 256

void create_pipe(int pipefd[2]);
void fork_process(int pipefd[2]);
void parent_process(int pipefd[2]);
void child_process(int pipefd[2]);
void handle_message(const char *message, char *response);
void cleanup(int pipefd[2]);

int main() {
    int pipefd[2];
    
    create_pipe(pipefd);
    fork_process(pipefd);
    
    return 0;
}

void create_pipe(int pipefd[2]) {
    if (pipe(pipefd) == -1) {
        perror("Pipe creation failed");
        exit(EXIT_FAILURE);
    }
}

void fork_process(int pipefd[2]) {
    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    } else if (pid > 0) {
        parent_process(pipefd);
    } else {
        child_process(pipefd);
    }
}

void parent_process(int pipefd[2]) {
    close(pipefd[0]); // Close unused read end
    
    char *messages[] = {"Hello, Child!", "How are you?", "Goodbye!", NULL};
    char response[BUFFER_SIZE];
    
    for (int i = 0; messages[i] != NULL; i++) {
        write(pipefd[1], messages[i], strlen(messages[i]) + 1); // Send message
        printf("Parent sent: %s\n", messages[i]);
        read(pipefd[1], response, BUFFER_SIZE); // Wait for response
        printf("Parent received: %s\n", response);
        sleep(1); // Sleep for a while to simulate processing time
    }
    
    close(pipefd[1]); // Close write end when done
}

void child_process(int pipefd[2]) {
    close(pipefd[1]); // Close unused write end
    
    char buffer[BUFFER_SIZE];
    char response[BUFFER_SIZE];
    
    while (read(pipefd[0], buffer, BUFFER_SIZE) > 0) { // Read messages from the parent
        printf("Child received: %s\n", buffer);
        handle_message(buffer, response);
        write(pipefd[0], response, strlen(response) + 1); // Send response back
    }
    
    close(pipefd[0]); // Close read end
    exit(EXIT_SUCCESS);
}

void handle_message(const char *message, char *response) {
    if (strcmp(message, "Hello, Child!") == 0) {
        strcpy(response, "Hello, Parent!");
    } else if (strcmp(message, "How are you?") == 0) {
        strcpy(response, "I'm fine, thanks!");
    } else if (strcmp(message, "Goodbye!") == 0) {
        strcpy(response, "Goodbye, Parent!");
    } else {
        strcpy(response, "Message not recognized.");
    }
}

void cleanup(int pipefd[2]) {
    close(pipefd[0]);
    close(pipefd[1]);
}