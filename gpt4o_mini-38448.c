//GPT-4o-mini DATASET v1.0 Category: Interprocess communication ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/stat.h>

#define FIFO_SERVER "server_fifo"
#define FIFO_CLIENT "client_fifo"
#define BUFFER_SIZE 128

void create_fifo(const char *fifo_name) {
    if (mkfifo(fifo_name, 0666) == -1) {
        perror("mkfifo");
        exit(EXIT_FAILURE);
    }
}

void server_process() {
    char buffer[BUFFER_SIZE];
    int fd_server, fd_client;

    // Open the server FIFO for reading
    fd_server = open(FIFO_SERVER, O_RDONLY);
    if (fd_server == -1) {
        perror("Server: open FIFO for reading");
        exit(EXIT_FAILURE);
    }

    // Open the client FIFO for writing
    fd_client = open(FIFO_CLIENT, O_WRONLY);
    if (fd_client == -1) {
        perror("Server: open FIFO for writing");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Read from the server FIFO
        if (read(fd_server, buffer, sizeof(buffer)) > 0) {
            printf("Server received: %s\n", buffer);
            // Send confirmation message to the client
            char response[] = "Message received!";
            write(fd_client, response, sizeof(response));
        } else {
            perror("Server: read from FIFO");
            break;
        }
    }

    // Close FIFOs
    close(fd_server);
    close(fd_client);
}

void client_process() {
    char buffer[BUFFER_SIZE];
    char message[] = "Hello, Server!";
    
    // Open the server FIFO for writing
    int fd_server = open(FIFO_SERVER, O_WRONLY);
    if (fd_server == -1) {
        perror("Client: open FIFO for writing");
        exit(EXIT_FAILURE);
    }

    // Open the client FIFO for reading
    int fd_client = open(FIFO_CLIENT, O_RDONLY);
    if (fd_client == -1) {
        perror("Client: open FIFO for reading");
        exit(EXIT_FAILURE);
    }

    // Send a message to the server
    write(fd_server, message, sizeof(message));
    printf("Client sent: %s\n", message);

    // Read response from the server
    read(fd_client, buffer, sizeof(buffer));
    printf("Client received: %s\n", buffer);

    // Close FIFOs
    close(fd_server);
    close(fd_client);
}

int main() {
    // Create FIFOs
    create_fifo(FIFO_SERVER);
    create_fifo(FIFO_CLIENT);

    pid_t pid = fork();

    if (pid < 0) {
        perror("Fork failed");
        exit(EXIT_FAILURE);
    }
    
    if (pid == 0) {
        // Child process: Client
        sleep(2); // Ensure server starts first
        client_process();
    } else {
        // Parent process: Server
        server_process();
        wait(NULL); // Wait for child to finish
    }

    // Clean up: Remove FIFOs
    unlink(FIFO_SERVER);
    unlink(FIFO_CLIENT);

    return 0;
}