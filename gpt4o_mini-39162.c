//GPT-4o-mini DATASET v1.0 Category: Cryptography Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>

#define BUFFER_SIZE 1024
#define SHIFT 3 // Shift for Caesar cipher

void encrypt(char *input, char *output) {
    for (int i = 0; input[i] != '\0'; i++) {
        output[i] = input[i] + SHIFT;
    }
    output[strlen(input)] = '\0'; // Null-terminate the string
}

void decrypt(char *input, char *output) {
    for (int i = 0; input[i] != '\0'; i++) {
        output[i] = input[i] - SHIFT;
    }
    output[strlen(input)] = '\0'; // Null-terminate the string
}

int main() {
    int pipe_encrypt[2];
    int pipe_decrypt[2];
    
    if (pipe(pipe_encrypt) == -1 || pipe(pipe_decrypt) == -1) {
        perror("Pipe failed");
        return 1;
    }

    pid_t pid = fork();
    
    if (pid < 0) {
        perror("Fork failed");
        return 1;
    }

    if (pid > 0) { // Parent process for encryption
        close(pipe_encrypt[0]); // Close reading end of encrypt pipe
        close(pipe_decrypt[1]); // Close writing end of decrypt pipe

        char input[BUFFER_SIZE];
        printf("Enter text to encrypt: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline

        // Encrypt the input
        char encrypted[BUFFER_SIZE];
        encrypt(input, encrypted);

        // Send encrypted data to child process
        write(pipe_encrypt[1], encrypted, strlen(encrypted) + 1);
        close(pipe_encrypt[1]); // Close writing end of encrypt pipe

        // Wait for child process to finish
        wait(NULL);
        
        // Read the decrypted data from child
        char decrypted[BUFFER_SIZE];
        read(pipe_decrypt[0], decrypted, sizeof(decrypted));
        printf("Decrypted text: %s\n", decrypted);

        close(pipe_decrypt[0]); // Close reading end of decrypt pipe
    } else { // Child process for decryption
        close(pipe_encrypt[1]); // Close writing end of encrypt pipe
        close(pipe_decrypt[0]); // Close reading end of decrypt pipe

        char encrypted[BUFFER_SIZE];
        
        // Read encrypted data from parent
        read(pipe_encrypt[0], encrypted, sizeof(encrypted));

        // Decrypt the data
        char decrypted[BUFFER_SIZE];
        decrypt(encrypted, decrypted);

        // Send decrypted data back to parent
        write(pipe_decrypt[1], decrypted, strlen(decrypted) + 1);
        close(pipe_decrypt[1]); // Close writing end of decrypt pipe

        close(pipe_encrypt[0]); // Close reading end of encrypt pipe
    }

    return 0;
}