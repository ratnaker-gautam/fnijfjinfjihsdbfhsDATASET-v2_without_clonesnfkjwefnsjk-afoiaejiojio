//GPT-4o-mini DATASET v1.0 Category: Encryption ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <wait.h>

#define MAX_MESSAGE_LENGTH 256
#define SHIFT 4

// Encrypt the message using a simple Caesar cipher
void encrypt(char *input, char *output) {
    for (int i = 0; input[i] != '\0'; i++) {
        output[i] = input[i] + SHIFT;
    }
    output[strlen(input)] = '\0';  // Null terminate the output
}

// Decrypt the message using the reverse Caesar cipher
void decrypt(char *input, char *output) {
    for (int i = 0; input[i] != '\0'; i++) {
        output[i] = input[i] - SHIFT;
    }
    output[strlen(input)] = '\0';  // Null terminate the output
}

// Function to be executed by child process for decryption
void decrypt_process(int read_fd, int write_fd) {
    char encrypted_message[MAX_MESSAGE_LENGTH];
    char decrypted_message[MAX_MESSAGE_LENGTH];

    // Read encrypted message from parent
    read(read_fd, encrypted_message, sizeof(encrypted_message));

    // Decrypt the message
    decrypt(encrypted_message, decrypted_message);

    // Write decrypted message back to parent
    write(write_fd, decrypted_message, sizeof(decrypted_message));
}

int main() {
    int pipe1[2], pipe2[2];
    pid_t pid;
    char message[MAX_MESSAGE_LENGTH];
    char encrypted_message[MAX_MESSAGE_LENGTH];
    char decrypted_message[MAX_MESSAGE_LENGTH];

    // Create pipes for IPC
    if (pipe(pipe1) == -1 || pipe(pipe2) == -1) {
        perror("pipe");
        exit(EXIT_FAILURE);
    }

    printf("Enter a message to encrypt: ");
    fgets(message, sizeof(message), stdin);
    message[strcspn(message, "\n")] = '\0';  // Remove newline character

    // Encrypt the message
    encrypt(message, encrypted_message);
    printf("Encrypted message: %s\n", encrypted_message);

    // Fork a process for decryption
    pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(EXIT_FAILURE);
    }

    if (pid == 0) { // Child Process
        // Close unused pipe ends
        close(pipe1[1]);  // Close write end of pipe1
        close(pipe2[0]);  // Close read end of pipe2

        decrypt_process(pipe1[0], pipe2[1]);  // Execute decryption
        close(pipe1[0]);  // Close the read end after using it
        close(pipe2[1]);  // Close the write end after using it
        exit(0);  // Child process completes
    } else { // Parent Process
        // Close unused pipe ends
        close(pipe1[0]);  // Close read end of pipe1
        close(pipe2[1]);  // Close write end of pipe2

        // Send encrypted message to child process
        write(pipe1[1], encrypted_message, sizeof(encrypted_message));

        // Wait for the child process to finish
        wait(NULL);

        // Read decrypted message from child process
        read(pipe2[0], decrypted_message, sizeof(decrypted_message));
        printf("Decrypted message: %s\n", decrypted_message);

        close(pipe1[1]);  // Close the write end after sending
        close(pipe2[0]);  // Close the read end after reading
    }

    return 0;
}