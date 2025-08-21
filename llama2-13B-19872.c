//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_PACKET_LENGTH 1024

struct client_info {
    int sock;
    char client_ip[16];
    char client_port[6];
};

int main(int argc, char *argv[]) {
    int listen_sock, client_sock;
    struct sockaddr_in listen_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_PACKET_LENGTH];
    struct client_info client_info;

    // Create a listening socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("socket failed");
        exit(1);
    }

    // Set up the listening address
    memset(&listen_addr, 0, sizeof(listen_addr));
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_addr.s_addr = INADDR_ANY;
    listen_addr.sin_port = htons(8080);

    // Bind the listening socket to the address and port
    if (bind(listen_sock, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_sock, 3) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &client_len)) < 0) {
            perror("accept failed");
            continue;
        }

        // Print the client's IP address and port
        printf("New client connection from IP address %s and port %s\n",
               inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        // Read data from the client
        read(client_sock, buffer, MAX_PACKET_LENGTH);

        // Print the client's data
        printf("Client data: %s\n", buffer);

        // Send a response back to the client
        char *message = "Hello, client!";
        send(client_sock, message, strlen(message), 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}