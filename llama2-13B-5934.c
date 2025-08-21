//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 100
#define BUFFER_SIZE 1024

struct client_info {
    int sock;
    char ip_addr[INET_ADDRSTRLEN];
};

int main(void) {
    int listen_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];
    struct client_info clients[MAX_CLIENT_CONNECTIONS];
    int num_clients = 0;

    // Create the listening socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the listening socket to the address and port
    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("accept failed");
            exit(1);
        }

        // Add the client to the list of connected clients
        clients[num_clients].sock = client_sock;
        inet_ntop(AF_INET, &client_addr.sin_addr, clients[num_clients].ip_addr, INET_ADDRSTRLEN);
        num_clients++;

        // Handle incoming data from the client
        while (1) {
            int bytes_read = read(client_sock, buffer, BUFFER_SIZE);
            if (bytes_read < 0) {
                perror("read failed");
                break;
            }
            printf("Received message from client: %s\n", buffer);

            // Send a response back to the client
            char *message = "Hello, client!";
            send(client_sock, message, strlen(message), 0);
        }

        // Close the client socket and free the client structure
        close(client_sock);
        clients[num_clients].sock = -1;
        num_clients--;
    }

    return 0;
}