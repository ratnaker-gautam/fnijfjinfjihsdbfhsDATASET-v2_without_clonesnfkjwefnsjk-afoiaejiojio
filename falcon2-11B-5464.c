//Falcon2-11B DATASET v1.0 Category: Building a SMTP Client ; Style: beginner-friendly
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 25

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <email-address>\n", argv[0]);
        return 1;
    }

    char* email = argv[1];
    char* msg = "From: user@example.com\nTo: user@example.com\nSubject: Test Message\n\nThis is a test message.";

    int sockfd;
    struct sockaddr_in server_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        perror("Error creating socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        return 1;
    }

    if (send(sockfd, msg, strlen(msg), 0) < 0) {
        perror("Error sending message");
        return 1;
    }

    if (recv(sockfd, msg, 1024, 0) < 0) {
        perror("Error receiving message");
        return 1;
    }

    printf("Message received: %s\n", msg);

    close(sockfd);

    return 0;
}