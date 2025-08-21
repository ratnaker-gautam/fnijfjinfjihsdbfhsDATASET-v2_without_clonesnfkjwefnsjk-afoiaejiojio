//Falcon-180B DATASET v1.0 Category: Building a POP3 Client ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 110
#define BUFFER_SIZE 1024
#define USERNAME "your_username"
#define PASSWORD "your_password"

int main() {
    int sockfd, n;
    char buffer[BUFFER_SIZE];
    struct sockaddr_in server_addr;
    char username[50] = USERNAME;
    char password[50] = PASSWORD;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    // Connect to server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("pop.gmail.com");

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    // Send USER command
    send(sockfd, username, strlen(username), 0);

    // Receive server response
    n = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (n <= 0) {
        printf("Error receiving server response\n");
        exit(1);
    }
    printf("Server response: %s\n", buffer);

    // Send PASS command
    send(sockfd, password, strlen(password), 0);

    // Receive server response
    n = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (n <= 0) {
        printf("Error receiving server response\n");
        exit(1);
    }
    printf("Server response: %s\n", buffer);

    // Send LIST command
    send(sockfd, "LIST\r\n", strlen("LIST\r\n"), 0);

    // Receive server response
    n = recv(sockfd, buffer, BUFFER_SIZE, 0);
    if (n <= 0) {
        printf("Error receiving server response\n");
        exit(1);
    }
    printf("Server response: %s\n", buffer);

    // Close socket
    close(sockfd);

    return 0;
}