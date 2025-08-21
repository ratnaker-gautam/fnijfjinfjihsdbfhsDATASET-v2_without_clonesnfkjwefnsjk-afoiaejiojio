//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define POP3_PORT 110
#define BUFFER_SIZE 1024

void handle_error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int open_connection(const char *hostname, int port) {
    int sockfd;
    struct sockaddr_in serv_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        handle_error("Socket creation failed");
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    
    // Convert IPv4 and IPv6 addresses from text to binary form
    if (inet_pton(AF_INET, hostname, &serv_addr.sin_addr) <= 0) {
        handle_error("Invalid address or address not supported");
    }
    
    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        handle_error("Connection to server failed");
    }

    return sockfd;
}

void send_command(int sockfd, const char *cmd) {
    char buffer[BUFFER_SIZE];
    snprintf(buffer, sizeof(buffer), "%s\r\n", cmd);
    send(sockfd, buffer, strlen(buffer), 0);

    // Read response from the server
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server response: %s", buffer);
}

void authenticate(int sockfd, const char *user, const char *pass) {
    char command[BUFFER_SIZE];

    snprintf(command, sizeof(command), "USER %s", user);
    send_command(sockfd, command);
    
    snprintf(command, sizeof(command), "PASS %s", pass);
    send_command(sockfd, command);
}

void list_messages(int sockfd) {
    send_command(sockfd, "LIST");
}

void retrieve_message(int sockfd, int msg_number) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "RETR %d", msg_number);
    send_command(sockfd, command);
}

void quit_connection(int sockfd) {
    send_command(sockfd, "QUIT");
    close(sockfd);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *hostname = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int sockfd = open_connection(hostname, POP3_PORT);

    // Read initial server response
    char buffer[BUFFER_SIZE];
    recv(sockfd, buffer, sizeof(buffer), 0);
    printf("Server response: %s", buffer);

    // Authenticate user
    authenticate(sockfd, username, password);

    // List messages
    list_messages(sockfd);

    // Suppose we want to retrieve the first message (if available)
    retrieve_message(sockfd, 1);

    // Quit the session
    quit_connection(sockfd);

    return 0;
}