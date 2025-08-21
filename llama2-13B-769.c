//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 10
#define PORT_RANGE 1024

struct client_data {
    int sock;
    char ip_address[INET_ADDRSTRLEN];
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    int client_count = 0;

    // Set up listening socket
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(8080)
    };
    listen(sock, MAX_CLIENT_CONNECTIONS);

    // Loop through incoming connections
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_len = sizeof(client_addr);
        int client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);

        // Print client IP address and port
        printf("New client connection from IP address: %s, port: %d\n",
            inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Store client data in array
        struct client_data *client_data = malloc(sizeof(struct client_data));
        client_data->sock = client_sock;
        inet_pton(AF_INET, &client_addr.sin_addr, client_data->ip_address);
        client_count++;

        // Check if we've reached the maximum number of clients
        if (client_count >= MAX_CLIENT_CONNECTIONS) {
            printf("Reached maximum number of clients: %d\n", MAX_CLIENT_CONNECTIONS);
            break;
        }

        // Handle client data
        handle_client_data(client_data);
    }

    // Close listening socket
    close(sock);

    return 0;
}

void handle_client_data(struct client_data *client_data) {
    // Do something with the client data
    // ...

    // Close client socket
    close(client_data->sock);
}