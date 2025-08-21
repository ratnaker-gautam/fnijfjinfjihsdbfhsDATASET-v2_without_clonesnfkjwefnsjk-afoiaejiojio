//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr;
    char *message = "Hello, World!";
    int message_len = strlen(message);

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set up server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    // Send message
    if (send(sock, message, message_len, 0) < 0) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    // Receive response
    char response[1024];
    memset(response, 0, sizeof(response));
    if (recv(sock, response, sizeof(response), 0) < 0) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    // Print response
    printf("Response: %s\n", response);

    // Close socket
    close(sock);

    return 0;
}