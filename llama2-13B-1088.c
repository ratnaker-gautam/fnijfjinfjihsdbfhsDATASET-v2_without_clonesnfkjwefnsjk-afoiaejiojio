//LLAMA2-13B DATASET v1.0 Category: Arithmetic ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sock;
    struct sockaddr_in server, client;
    char buffer[1024];
    int sum = 0;

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    // Set up the server address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket to the address and port
    if (bind(sock, (struct sockaddr*) &server, sizeof(server)) < 0) {
        perror("binding failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(1);
    }

    printf("Server listening on port %d...\n", PORT);

    // Spawn multiple client processes to perform the calculations
    for (int i = 0; i < 10; i++) {
        // Fork a new process
        pid_t pid = fork();
        if (pid < 0) {
            perror("fork failed");
            exit(1);
        }

        // If the fork was successful, set up the client socket and connect to the server
        if (pid > 0) {
            // Create the client socket
            int client_sock = socket(AF_INET, SOCK_STREAM, 0);
            if (client_sock < 0) {
                perror("socket creation failed");
                exit(1);
            }

            // Set up the client address
            struct sockaddr_in client;
            memset(&client, 0, sizeof(client));
            client.sin_family = AF_INET;
            client.sin_addr.s_addr = INADDR_ANY;
            client.sin_port = htons(PORT);

            // Connect the client to the server
            if (connect(client_sock, (struct sockaddr*) &server, sizeof(server)) < 0) {
                perror("connect failed");
                exit(1);
            }

            // Perform the calculation and send the result back to the server
            int num = rand() % 100;
            char buffer[1024];
            sprintf(buffer, "%d", num);
            send(client_sock, buffer, strlen(buffer), 0);

            // Close the client socket
            close(client_sock);
        }
    }

    // Loop forever to receive and combine the results from the client processes
    while (1) {
        // Receive a message from a client process
        int client_sock = accept(sock, NULL, NULL);
        char buffer[1024];
        recv(client_sock, buffer, 1024, 0);

        // Combine the result with the previous sum
        sum += atoi(buffer);

        // Send the combined result back to the client
        char result[1024];
        sprintf(result, "%d", sum);
        send(client_sock, result, strlen(result), 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}