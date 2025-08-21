//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void)
{
    int sock, client_sock;
    struct sockaddr_in server, client;
    socklen_t client_len = sizeof(client);
    char buffer[1024];

    // Create the server socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Set address and port number
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    // Bind the server socket
    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("binding failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    while (1) {
        // Accept an incoming connection
        if ((client_sock = accept(sock, (struct sockaddr *)&client, &client_len)) < 0) {
            perror("accept failed");
            continue;
        }

        // Read data from the client
        read(client_sock, buffer, 1024);

        // Check if the client is trying to connect from a trusted IP address
        if (is_trusted_ip(client.sin_addr.s_addr)) {
            // If the client is trusted, allow the connection
            printf("Connection accepted from trusted IP %s\n", inet_ntoa(client.sin_addr));
        } else {
            // If the client is not trusted, drop the connection
            printf("Connection dropped from untrusted IP %s\n", inet_ntoa(client.sin_addr));
            close(client_sock);
            continue;
        }

        // Send a response back to the client
        send(client_sock, "Hello, client!", 13, 0);

        // Close the client socket
        close(client_sock);
    }

    return 0;
}

int is_trusted_ip(in_addr_t ip)
{
    // Check if the IP address is in the list of trusted IP addresses
    if (strcmp(ip, "192.168.1.1") == 0) {
        return 1;
    } else {
        return 0;
    }
}