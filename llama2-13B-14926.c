//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 5
#define MAX_PACKET_SIZE 1024

struct client_info {
    int sock;
    char ip_addr[INET_ADDRSTRLEN];
};

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(8080)
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, MAX_CLIENT_CONNECTIONS);

    printf("Firewall listening on port 8080...\n");

    while (1) {
        struct client_info client;
        socklen_t client_len = sizeof(client);
        int client_sock = accept(sock, (struct sockaddr *)&client, &client_len);

        // Check if the client is trusted
        if (strcmp(client.ip_addr, "192.168.1.1") != 0) {
            // Block the client if it's not trusted
            close(client_sock);
            continue;
        }

        // Allow the client to connect
        char buffer[MAX_PACKET_SIZE];
        recv(client_sock, buffer, MAX_PACKET_SIZE, 0);
        printf("Received message from client: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, trusted client!";
        send(client_sock, message, strlen(message), 0);

        // Close the connection
        close(client_sock);
    }

    return 0;
}