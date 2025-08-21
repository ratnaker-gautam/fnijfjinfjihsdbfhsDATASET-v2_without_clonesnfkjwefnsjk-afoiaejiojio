//Falcon-180B DATASET v1.0 Category: Building a SMTP Client ; Style: peaceful
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <fcntl.h>

#define PORT 25
#define MAX_DATA 1024
#define HOST "smtp.gmail.com"

int main() {
    int sockfd;
    struct sockaddr_in servaddr;
    char buffer[MAX_DATA];
    int n;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error opening socket\n");
        exit(0);
    }

    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    inet_pton(AF_INET, HOST, &servaddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("Error connecting to server\n");
        exit(0);
    }

    printf("Connected to server\n");

    char* from = "sender@example.com";
    char* to = "recipient@example.com";
    char* subject = "Test Email";
    char* message = "This is a test email sent using SMTP protocol.";

    char* header = "From: %s\r\nTo: %s\r\nSubject: %s\r\n\r\n";
    char formatted_header[MAX_DATA];
    sprintf(formatted_header, header, from, to, subject);

    send(sockfd, formatted_header, strlen(formatted_header), 0);
    send(sockfd, message, strlen(message), 0);

    close(sockfd);

    return 0;
}