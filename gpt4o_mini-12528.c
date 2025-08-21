//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <openssl/ssl.h>
#include <openssl/err.h>

#define POP3_PORT 110
#define BUFFER_SIZE 1024

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int sockfd, const char *cmd, char *response) {
    send(sockfd, cmd, strlen(cmd), 0);
    send(sockfd, "\r\n", 2, 0);
    recv(sockfd, response, BUFFER_SIZE - 1, 0);
}

void fetch_mail(int sockfd) {
    char buffer[BUFFER_SIZE];
    send_command(sockfd, "USER your_username", buffer); // Replace with actual username
    printf("Response: %s\n", buffer);

    send_command(sockfd, "PASS your_password", buffer); // Replace with actual password
    printf("Response: %s\n", buffer);

    send_command(sockfd, "LIST", buffer);
    printf("Response: %s\n", buffer);
    
    char *ptr = strtok(buffer, "\n");
    while (ptr != NULL) {
        printf("%s\n", ptr); // Print message list
        ptr = strtok(NULL, "\n");
    }

    send_command(sockfd, "RETR 1", buffer); // Retrieve the first email
    printf("Email content:\n%s\n", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <POP3 server address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    const char *pop3_server = argv[1];

    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        handle_error("Socket creation failed");
    }

    // Setting up the server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, pop3_server, &server_addr.sin_addr) <= 0) {
        handle_error("Invalid address or Address not supported");
    }

    // Connecting to the POP3 server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        handle_error("Connection to the server failed");
    }
    
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, BUFFER_SIZE - 1, 0);
    printf("Connected: %s\n", buffer);

    fetch_mail(sockfd);

    send_command(sockfd, "QUIT", buffer); // End session
    printf("QUIT Response: %s\n", buffer);

    close(sockfd);
    return EXIT_SUCCESS;
}