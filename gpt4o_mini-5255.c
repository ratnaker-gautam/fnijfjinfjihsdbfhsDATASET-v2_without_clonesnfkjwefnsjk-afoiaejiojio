//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define MAX_BUFFER 4096
#define POP3_PORT 110

void initiate_socket(int *sockfd, struct sockaddr_in *server_address, const char *hostname);
void conduct_pop3_session(int sockfd);
void retrieve_email(int sockfd, const char *command);
void cleanup_and_exit(int sockfd);

int main() {
    int sockfd;
    struct sockaddr_in server_address;
    char hostname[256];

    printf("Enter POP3 server hostname: ");
    fgets(hostname, sizeof(hostname), stdin);
    hostname[strcspn(hostname, "\n")] = '\0'; // Remove newline character

    initiate_socket(&sockfd, &server_address, hostname);
    conduct_pop3_session(sockfd);

    cleanup_and_exit(sockfd);
    return 0;
}

void initiate_socket(int *sockfd, struct sockaddr_in *server_address, const char *hostname) {
    *sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (*sockfd < 0) {
        perror("Failed to create socket");
        exit(EXIT_FAILURE);
    }

    memset(server_address, 0, sizeof(*server_address));
    server_address->sin_family = AF_INET;
    server_address->sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, hostname, &server_address->sin_addr) <= 0) {
        perror("Invalid address/ Address not supported");
        exit(EXIT_FAILURE);
    }

    if (connect(*sockfd, (struct sockaddr *)server_address, sizeof(*server_address)) < 0) {
        perror("Connection failed");
        exit(EXIT_FAILURE);
    }

    char buffer[MAX_BUFFER];
    read(*sockfd, buffer, sizeof(buffer) - 1);
    printf("Server greetings: %s\n", buffer);
}

void conduct_pop3_session(int sockfd) {
    char command[MAX_BUFFER];
    char buffer[MAX_BUFFER];
    
    snprintf(command, sizeof(command), "USER <your_username>\r\n"); // Replace with correct username
    write(sockfd, command, strlen(command));
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("USER response: %s\n", buffer);

    snprintf(command, sizeof(command), "PASS <your_password>\r\n"); // Replace with correct password
    write(sockfd, command, strlen(command));
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("PASS response: %s\n", buffer);

    // Retrieve number of messages
    retrieve_email(sockfd, "STAT\r\n");

    // List messages
    retrieve_email(sockfd, "LIST\r\n");

    // Retrieve a specific message (for example, the first)
    retrieve_email(sockfd, "RETR 1\r\n");

    // Quit the session
    snprintf(command, sizeof(command), "QUIT\r\n");
    write(sockfd, command, strlen(command));
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("QUIT response: %s\n", buffer);
}

void retrieve_email(int sockfd, const char *command) {
    char buffer[MAX_BUFFER];

    write(sockfd, command, strlen(command));
    read(sockfd, buffer, sizeof(buffer) - 1);
    printf("%s response: %s\n", command, buffer);
}

void cleanup_and_exit(int sockfd) {
    close(sockfd);
    printf("Connection closed. Exiting the program...\n");
    exit(EXIT_SUCCESS);
}