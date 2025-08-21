//LLAMA2-13B DATASET v1.0 Category: Interprocess communication ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define BUFFER_SIZE 1024
#define PORT 8080

typedef struct {
    int id;
    char message[BUFFER_SIZE];
} message_t;

int main() {
    // Create a shared memory segment for message passing
    key_t key = IPC_PRIVATE;
    int shmid = shmget(key, sizeof(message_t), IPC_CREAT | 0644);
    if (shmid == -1) {
        perror("shmget");
        exit(EXIT_FAILURE);
    }

    // Create a socket for communication
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Loop indefinitely to handle incoming connections
    while (1) {
        // Accept an incoming connection
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Read the message from the client
        message_t message;
        read(client_sock, &message, sizeof(message_t));

        // Send the message to all other processes
        for (int i = 0; i < getpid() + 1; i++) {
            if (i != getpid()) {
                // Send the message to the other process
                write(i, message.message, strlen(message.message));
            }
        }

        // Clean up and exit
        close(client_sock);
    }

    return 0;
}