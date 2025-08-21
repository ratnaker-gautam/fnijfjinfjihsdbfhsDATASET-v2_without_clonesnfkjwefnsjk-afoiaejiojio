//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <errno.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in servaddr;
    char buffer[BUFFER_SIZE];
    char username[50];
    char password[50];
    char response[BUFFER_SIZE];
    int n;

    // Initialize socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Connect to POP3 server
    memset(&servaddr, 0, sizeof(servaddr));
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(110);
    inet_pton(AF_INET, "localhost", &servaddr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Authenticate with POP3 server
    printf("Enter username: ");
    fgets(username, sizeof(username), stdin);
    printf("Enter password: ");
    fgets(password, sizeof(password), stdin);
    strcat(username, "\r\n");
    strcat(password, "\r\n");
    send(sockfd, username, strlen(username), 0);
    send(sockfd, password, strlen(password), 0);

    // Receive response from server
    n = recv(sockfd, response, BUFFER_SIZE, 0);
    if (n < 0) {
        printf("Error receiving response\n");
        exit(1);
    }

    printf("Response: %s", response);

    // Close socket
    close(sockfd);

    return 0;
}