//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: scalable
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 100
#define MAX_PACKET_SIZE 1024

struct client_connection {
    int sock;
    char ip_addr[INET_ADDRSTRLEN];
};

int main(int argc, char *argv[]) {
    int listen_sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_PACKET_SIZE];
    struct client_connection clients[MAX_CLIENT_CONNECTIONS];
    int client_count = 0;

    // Create the listen socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock == -1) {
        perror("socket failed");
        exit(1);
    }

    // Set up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    // Bind the listen socket to the address and port
    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_sock, 5) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        // Accept an incoming connection
        client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock == -1) {
            perror("accept failed");
            exit(1);
        }

        // Add the client to the list of connected clients
        clients[client_count].sock = client_sock;
        inet_ntop(AF_INET, &client_addr.sin_addr, clients[client_count].ip_addr, sizeof(clients[client_count].ip_addr));
        client_count++;

        // Handle incoming packets from the client
        while (1) {
            recvfrom(client_sock, buffer, MAX_PACKET_SIZE, 0, NULL, NULL);
            if (strcmp(buffer, "QUIT") == 0) {
                break;
            }

            // Send a response packet back to the client
            sendto(client_sock, "Hello, client!", 13, 0, (struct sockaddr *)&client_addr, sizeof(client_addr));
        }

        // Close the client socket and remove it from the list of connected clients
        close(client_sock);
        client_count--;
    }

    return 0;
}