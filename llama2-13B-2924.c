//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_CLIENTS 10

struct client_info {
    int sock;
    struct sockaddr_in client_addr;
    char client_name[MAX_CLIENT_LENGTH];
};

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set up the socket address structure
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    // Bind the socket to the address and port
    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection
    struct client_info client;
    socklen_t client_len = sizeof(client);
    if (accept(sock, (struct sockaddr *)&client.client_addr, &client_len) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Print the client address and name
    printf("Client connected from IP address %s and port %d\n",
           inet_ntoa(client.client_addr.sin_addr),
           ntohs(client.client_addr.sin_port));

    // Receive data from the client
    char buffer[1024];
    while (1) {
        int bytes_received = recv(sock, buffer, 1024, 0);
        if (bytes_received < 0) {
            perror("recv failed");
            break;
        }
        printf("Received message from client: %s\n", buffer);
    }

    // Send a message back to the client
    char message[] = "Hello, client!";
    send(sock, message, strlen(message), 0);

    // Close the socket
    close(sock);

    return 0;
}