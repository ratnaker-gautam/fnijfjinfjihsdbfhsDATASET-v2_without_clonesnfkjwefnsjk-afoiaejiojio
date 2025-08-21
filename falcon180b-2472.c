//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <fcntl.h>

#define PORT 25
#define MAX_LINE 1024

int main(int argc, char *argv[]) {
    int sockfd, numbytes;
    char *host;
    struct sockaddr_in server;
    char buffer[MAX_LINE];

    // Get the hostname from command line arguments
    if (argc < 3) {
        printf("Usage: %s <hostname> <email-address>\n", argv[0]);
        exit(0);
    }
    host = argv[1];
    char *email = argv[2];

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket failed");
        exit(0);
    }

    // Set up the server's address
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, host, &server.sin_addr);

    // Connect to the server
    if (connect(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("connect failed");
        exit(0);
    }

    // Send HELO command
    send(sockfd, "HELO ", 5, 0);

    // Send MAIL FROM command
    sprintf(buffer, "MAIL FROM:<%s> ", email);
    send(sockfd, buffer, strlen(buffer), 0);

    // Send RCPT TO command
    sprintf(buffer, "RCPT TO:<%s> ", email);
    send(sockfd, buffer, strlen(buffer), 0);

    // Send DATA command
    send(sockfd, "DATA ", 5, 0);

    // Send email message
    FILE *fp;
    fp = fopen("message.txt", "r");
    char ch;
    while ((ch = fgetc(fp))!= EOF) {
        send(sockfd, &ch, 1, 0);
    }
    fclose(fp);

    // Send a dot on a line by itself
    send(sockfd, ". ", 2, 0);

    // Close connection
    close(sockfd);

    return 0;
}