//Falcon2-11B DATASET v1.0 Category: Browser Plugin ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>
#include <netinet/tcp.h>

#define MAX_BUFFER_SIZE 1024
#define SERVER_IP "127.0.0.1"
#define SERVER_PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[MAX_BUFFER_SIZE];

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Fill server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(SERVER_PORT);
    if (inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        exit(EXIT_FAILURE);
    }

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Send HTTP request
    printf("Sending HTTP request...\n");
    sprintf(buffer, "GET / HTTP/1.1\r\nHost: %s\r\n\r\n", SERVER_IP);
    write(sockfd, buffer, strlen(buffer));

    // Read HTTP response
    printf("Reading HTTP response...\n");
    n = read(sockfd, buffer, MAX_BUFFER_SIZE);
    if (n < 0) {
        perror("read error");
        exit(EXIT_FAILURE);
    }
    printf("%s\n", buffer);

    // Close socket
    printf("Closing socket...\n");
    close(sockfd);
    printf("Socket closed successfully.\n");

    return 0;
}