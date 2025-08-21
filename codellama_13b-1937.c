//Code Llama-13B DATASET v1.0 Category: Client Server Application ; Style: inquisitive
// Client Server Application Example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Function to establish a connection to a server
int establishConnection(int *sockfd, struct sockaddr_in *server_addr) {
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    server_addr->sin_family = AF_INET;
    server_addr->sin_port = htons(8080);
    server_addr->sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(*sockfd, (struct sockaddr *)server_addr, sizeof(*server_addr)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }
    return 0;
}

// Function to send a message to the server
int sendMessage(int sockfd, char *message) {
    char buffer[256];
    int n;

    sprintf(buffer, "%s", message);
    n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("ERROR writing to socket");
        exit(1);
    }
    return 0;
}

// Function to receive a message from the server
int receiveMessage(int sockfd) {
    char buffer[256];
    int n;

    n = read(sockfd, buffer, 255);
    if (n < 0) {
        perror("ERROR reading from socket");
        exit(1);
    }
    printf("Received: %s\n", buffer);
    return 0;
}

int main() {
    int sockfd, port;
    struct sockaddr_in server_addr;
    char message[256];

    establishConnection(&sockfd, &server_addr);

    printf("Enter message to send to server: ");
    fgets(message, 255, stdin);
    sendMessage(sockfd, message);

    receiveMessage(sockfd);

    close(sockfd);
    return 0;
}