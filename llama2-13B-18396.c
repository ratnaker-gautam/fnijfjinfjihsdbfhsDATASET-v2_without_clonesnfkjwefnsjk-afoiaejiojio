//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_PACKET_LEN 65535

struct client_info {
    int sock;
    char ip[16];
    char username[64];
};

int main(int argc, char *argv[]) {
    int listen_sock, client_sock;
    struct sockaddr_in listen_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[MAX_PACKET_LEN];
    struct client_info client_info;

    // Create the listen socket
    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("Error creating listen socket");
        exit(1);
    }

    // Set up the listen address
    memset(&listen_addr, 0, sizeof(listen_addr));
    listen_addr.sin_family = AF_INET;
    listen_addr.sin_port = htons(8080);
    listen_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind the listen socket to the address and port
    if (bind(listen_sock, (struct sockaddr *)&listen_addr, sizeof(listen_addr)) < 0) {
        perror("Error binding listen socket");
        exit(1);
    }

    // Listen for incoming connections
    if (listen(listen_sock, 3) < 0) {
        perror("Error listening for incoming connections");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        // Accept an incoming connection
        client_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock < 0) {
            perror("Error accepting incoming connection");
            exit(1);
        }

        printf("Connection accepted from IP address %s\n", inet_ntoa(client_addr.sin_addr));

        // Read data from the client
        read(client_sock, buffer, MAX_PACKET_LEN);
        printf("Received message from client: %s\n", buffer);

        // Check if the client's IP address is in the allow list
        if (strstr(buffer, "from: 192.168.1.1") != NULL) {
            // Allow the connection
            printf("Connection allowed from IP address %s\n", inet_ntoa(client_addr.sin_addr));
        } else {
            // Deny the connection
            printf("Connection denied from IP address %s\n", inet_ntoa(client_addr.sin_addr));
            close(client_sock);
        }

        // Close the client socket
        close(client_sock);
    }

    return 0;
}