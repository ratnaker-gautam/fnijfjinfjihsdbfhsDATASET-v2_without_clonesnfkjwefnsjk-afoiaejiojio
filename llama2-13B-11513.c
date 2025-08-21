//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void) {
    int sock;
    struct sockaddr_in server;
    char buffer[256];

    // Example 1: Listening for incoming connections
    sock = socket(AF_INET, SOCK_STREAM, 0);
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sock, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Listening for incoming connections...\n");

    // Example 2: Accepting incoming connections
    while (1) {
        int client_sock;
        socklen_t client_len = sizeof(struct sockaddr_in);
        client_sock = accept(sock, (struct sockaddr *)&server, &client_len);

        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        printf("Connection accepted from client IP address: %s\n",
               inet_ntoa(server.sin_addr));

        // Example 3: Sending a message to the client
        send(client_sock, "Hello, client!", 13, 0);

        // Example 4: Closing the connection
        close(client_sock);
    }

    // Example 5: Closing the listening socket
    close(sock);

    return 0;
}