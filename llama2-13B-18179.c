//LLAMA2-13B DATASET v1.0 Category: Benchmarking ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 100
#define BENCHMARK_ITERATIONS 10000

int main(int argc, char **argv) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[1024];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(12345);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENT_CONNECTIONS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Spawn client processes to connect to the server
    pid_t client_pid;
    for (int i = 0; i < BENCHMARK_ITERATIONS; i++) {
        client_pid = fork();
        if (client_pid == 0) {
            // In child process, connect to the server
            memset(&client_addr, 0, sizeof(client_addr));
            client_addr.sin_family = AF_INET;
            client_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
            client_addr.sin_port = htons(12345);

            if (connect(client_sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) < 0) {
                perror("connect failed");
                exit(EXIT_FAILURE);
            }

            // Send a message to the server
            strcpy(buffer, "Hello, server!");
            send(client_sock, buffer, strlen(buffer), 0);

            // Receive a message from the server
            recv(client_sock, buffer, 1024, 0);

            // Print the received message
            printf("Received message: %s\n", buffer);

            // Exit the child process
            exit(EXIT_SUCCESS);
        } else {
            // In parent process, accept the incoming connection
            if ((client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len)) < 0) {
                perror("accept failed");
                exit(EXIT_FAILURE);
            }
        }
    }

    // Close the server socket
    close(sock);

    return 0;
}