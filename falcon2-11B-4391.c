//Falcon2-11B DATASET v1.0 Category: Network Ping Test ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 80

// Function to send a ping request to the specified host and port
void sendPingRequest(char* host, int port) {
    int sockfd, len;
    struct sockaddr_in servaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        perror("Error opening socket");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &servaddr, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(port);

    if (inet_pton(AF_INET, host, &servaddr.sin_addr) <= 0) {
        perror("Invalid address");
        exit(EXIT_FAILURE);
    }

    if (connect(sockfd, (struct sockaddr *) &servaddr, sizeof(servaddr)) == -1) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    char buffer[100] = "GET / HTTP/1.1\r\nHost: ";
    strcat(buffer, host);
    strcat(buffer, " HTTP/1.1\r\n\r\n");

    len = strlen(buffer);
    if (send(sockfd, buffer, len, 0) < 0) {
        perror("Error sending data");
        exit(EXIT_FAILURE);
    }

    close(sockfd);
}

int main() {
    char host[256];
    int port = PORT;

    printf("Enter host to ping: ");
    fgets(host, 255, stdin);

    sendPingRequest(host, port);

    return 0;
}