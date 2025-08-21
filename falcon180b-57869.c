//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define MAX_LINE 1024
#define SERVER_PORT 25
#define SERVER_ADDR "127.0.0.1"

int main(int argc, char *argv[]) {
    int sockfd, n;
    struct sockaddr_in server_addr;
    char buffer[MAX_LINE];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error: Could not create socket.\n");
        exit(1);
    }

    // Set up server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr);

    // Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error: Could not connect to server.\n");
        exit(1);
    }

    // Send HELO command
    sprintf(buffer, "HELO %s\r\n", argv[0]);
    send(sockfd, buffer, strlen(buffer), 0);

    // Send MAIL FROM command
    sprintf(buffer, "MAIL FROM: <%s>\r\n", argv[0]);
    send(sockfd, buffer, strlen(buffer), 0);

    // Send RCPT TO command
    sprintf(buffer, "RCPT TO: <%s>\r\n", argv[1]);
    send(sockfd, buffer, strlen(buffer), 0);

    // Send DATA command
    sprintf(buffer, "DATA\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // Send message body
    char *message = "Hello, world!\r\n";
    send(sockfd, message, strlen(message), 0);

    // Send QUIT command
    sprintf(buffer, "QUIT\r\n");
    send(sockfd, buffer, strlen(buffer), 0);

    // Close socket
    close(sockfd);

    return 0;
}