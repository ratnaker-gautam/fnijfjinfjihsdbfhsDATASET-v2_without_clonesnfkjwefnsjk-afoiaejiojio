//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <unistd.h>

#define BUFFER_SIZE 1024

// Post-apocalyptic messaging protocol codes
#define CODE_RAID 1
#define CODE_SCAVENGE 2
#define CODE_HELP 3

// Server function
void server() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len;
    char buffer[BUFFER_SIZE];
    int code, payload_size;

    // Create server socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind server socket to address
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Listen for client connections
    if (listen(server_socket, 1) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    // Accept client connection
    client_addr_len = sizeof(client_addr);
    client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
    if (client_socket < 0) {
        perror("accept");
        exit(EXIT_FAILURE);
    }

    // Receive and process client requests
    while (1) {
        // Receive code and payload size
        if (recv(client_socket, buffer, 2 * sizeof(int), 0) < 0) {
            perror("recv");
            exit(EXIT_FAILURE);
        }
        memcpy(&code, buffer, sizeof(code));
        memcpy(&payload_size, buffer + sizeof(code), sizeof(payload_size));

        // Process request
        switch (code) {
            case CODE_RAID:
                // Receive raid request
                if (recv(client_socket, buffer, payload_size, 0) < 0) {
                    perror("recv");
                    exit(EXIT_FAILURE);
                }
                printf("Received raid request: %s\n", buffer);

                // Process raid request
                // ...

                // Send response
                strcpy(buffer, "Raid completed.");
                payload_size = strlen(buffer) + 1;
                if (send(client_socket, buffer, payload_size, 0) < 0) {
                    perror("send");
                    exit(EXIT_FAILURE);
                }
                break;

            case CODE_SCAVENGE:
                // Receive scavenge request
                if (recv(client_socket, buffer, payload_size, 0) < 0) {
                    perror("recv");
                    exit(EXIT_FAILURE);
                }
                printf("Received scavenge request: %s\n", buffer);

                // Process scavenge request
                // ...

                // Send response
                strcpy(buffer, "Scavenge completed.");
                payload_size = strlen(buffer) + 1;
                if (send(client_socket, buffer, payload_size, 0) < 0) {
                    perror("send");
                    exit(EXIT_FAILURE);
                }
                break;

            case CODE_HELP:
                // Receive help request
                printf("Received help request.\n");

                // Send response
                strcpy(buffer, "Use CODE_RAID to raid, CODE_SCAVENGE to scavenge.");
                payload_size = strlen(buffer) + 1;
                if (send(client_socket, buffer, payload_size, 0) < 0) {
                    perror("send");
                    exit(EXIT_FAILURE);
                }
                break;

            default:
                // Unknown code
                printf("Received unknown code: %d\n", code);
                break;
        }
    }

    // Close client and server sockets
    close(client_socket);
    close(server_socket);
}

// Client function
void client() {
    int client_socket;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int code, payload_size;

    // Create client socket
    client_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (client_socket < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(8080);

    // Connect to server
    if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        exit(EXIT_FAILURE);
    }

    // Send raid request
    code = CODE_RAID;
    strcpy(buffer, "Requesting raid assistance.");
    payload_size = strlen(buffer) + 1;
    if (send(client_socket, buffer, payload_size, 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive raid response
    if (recv(client_socket, buffer, payload_size, 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("Received raid response: %s\n", buffer);

    // Send scavenge request
    code = CODE_SCAVENGE;
    strcpy(buffer, "Requesting scavenge assistance.");
    payload_size = strlen(buffer) + 1;
    if (send(client_socket, buffer, payload_size, 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive scavenge response
    if (recv(client_socket, buffer, payload_size, 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("Received scavenge response: %s\n", buffer);

    // Send help request
    code = CODE_HELP;
    strcpy(buffer, "Requesting help.");
    payload_size = strlen(buffer) + 1;
    if (send(client_socket, buffer, payload_size, 0) < 0) {
        perror("send");
        exit(EXIT_FAILURE);
    }

    // Receive help response
    if (recv(client_socket, buffer, payload_size, 0) < 0) {
        perror("recv");
        exit(EXIT_FAILURE);
    }
    printf("Received help response: %s\n", buffer);

    // Close client socket
    close(client_socket);
}

int main() {
    // Start server and client
    pid_t pid = fork();
    if (pid == 0) {
        // Child process (client)
        client();
    } else {
        // Parent process (server)
        server();
    }

    return 0;
}