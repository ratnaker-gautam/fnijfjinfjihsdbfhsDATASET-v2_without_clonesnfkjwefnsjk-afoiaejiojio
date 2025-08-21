//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

struct sockaddr_in server_addr;
int sockfd;
char msg[100];

void error(char* msg) {
    perror(msg);
    exit(0);
}

int main() {
    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Socket failed");
    }

    // Initialize server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        error("Connect failed");
    }

    // Send message to server
    strcpy(msg, "Hello, server!");
    if (send(sockfd, msg, strlen(msg), 0) < 0) {
        error("Send failed");
    }

    // Receive message from server
    if (recv(sockfd, msg, sizeof(msg), 0) < 0) {
        error("Recv failed");
    }
    printf("Server message: %s\n", msg);

    // Close socket
    if (close(sockfd) < 0) {
        error("Close failed");
    }

    return 0;
}