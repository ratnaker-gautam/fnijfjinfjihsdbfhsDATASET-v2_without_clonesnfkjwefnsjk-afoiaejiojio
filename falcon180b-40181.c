//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char *message = "Hello, World!";
    int len;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    printf("Socket created\n");

    // Set up server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("connect failed");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server\n");

    // Send message to server
    len = strlen(message) + 1;
    if (send(sockfd, message, len, 0) == -1) {
        perror("send failed");
        exit(EXIT_FAILURE);
    }

    printf("Message sent: %s\n", message);

    // Receive response from server
    char response[1024];
    memset(response, 0, sizeof(response));
    len = recv(sockfd, response, sizeof(response), 0);
    if (len == -1) {
        perror("recv failed");
        exit(EXIT_FAILURE);
    }

    printf("Response received: %s\n", response);

    // Close socket
    close(sockfd);

    return 0;
}