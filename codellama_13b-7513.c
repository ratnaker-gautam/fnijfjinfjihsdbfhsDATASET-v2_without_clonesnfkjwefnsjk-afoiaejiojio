//Code Llama-13B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int sock, n;
    struct sockaddr_in servaddr, cliaddr;
    char buffer[1024];

    // Create a UDP socket
    if ((sock = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Initialize server address structure
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(8888);
    inet_pton(AF_INET, "127.0.0.1", &servaddr.sin_addr);

    // Bind the socket to the server address
    if (bind(sock, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for incoming connections
    listen(sock, 3);

    // Accept an incoming connection
    if ((n = accept(sock, (struct sockaddr *)&cliaddr, &n)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Receive data from the client
    n = recv(n, buffer, 1024, 0);

    // Send the received data back to the client
    send(n, buffer, n, 0);

    // Close the socket
    close(sock);

    return 0;
}