//MISTRAL-7B DATASET v1.0 Category: Building a IMAP Client ; Style: invasive
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define SERVER_PORT 143
#define BUFFER_SIZE 1024
#define USERNAME "your_username"
#define PASSWORD "your_password"

int main() {
    int sockfd, new_sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int read_size;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    // Connect to the IMAP server
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("connection failed");
        exit(EXIT_FAILURE);
    }

    // Login to the IMAP server
    write(sockfd, "a0 login ", 7);
    write(sockfd, USERNAME, strlen(USERNAME));
    write(sockfd, "\r\n", 2);
    write(sockfd, PASSWORD, strlen(PASSWORD));
    write(sockfd, "\r\n", 2);

    // Select the first mailbox (INBOX)
    write(sockfd, "a1 select INBOX\r\n", 13);

    while (1) {
        read_size = recv(sockfd, buffer, BUFFER_SIZE, 0);
        if (read_size <= 0) {
            perror("read error");
            exit(EXIT_FAILURE);
        }

        printf("%s", buffer);

        if (strstr(buffer, "SEEN") != NULL) {
            // Process the email
            // ...
        }

        if (strstr(buffer, "NO") != NULL) {
            // Handle error
            printf("Error: %s\n", strstr(buffer, "NO") + 2);
            break;
        }
    }

    // Logout from the IMAP server
    write(sockfd, "a0 logout\r\n", 7);

    close(sockfd);

    return EXIT_SUCCESS;
}