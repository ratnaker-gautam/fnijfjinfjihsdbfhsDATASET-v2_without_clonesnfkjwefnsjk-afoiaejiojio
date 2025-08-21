//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <netinet/in.h>

#define PORT 110 // Standard POP3 port
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void pop3_send_command(int sockfd, const char *command) {
    write(sockfd, command, strlen(command));
    write(sockfd, "\r\n", 2); // Send command followed by CRLF
}

void pop3_receive_response(int sockfd, char *buffer, size_t size) {
    memset(buffer, 0, size);
    read(sockfd, buffer, size - 1);
}

void pop3_login(int sockfd, const char *username, const char *password) {
    char buffer[BUFFER_SIZE];

    // Send USER command
    pop3_send_command(sockfd, username);
    pop3_receive_response(sockfd, buffer, sizeof(buffer));
    printf("Server Response: %s", buffer);

    // Send PASS command
    pop3_send_command(sockfd, password);
    pop3_receive_response(sockfd, buffer, sizeof(buffer));
    printf("Server Response: %s", buffer);
}

void pop3_list_messages(int sockfd) {
    char buffer[BUFFER_SIZE];

    // Send LIST command
    pop3_send_command(sockfd, "LIST");
    pop3_receive_response(sockfd, buffer, sizeof(buffer));
    printf("Server Response: %s", buffer);

    // Process the listing
    // Note: For simplicity, we are not showing the individual message numbers
    while (strstr(buffer, ".") == NULL) {
        pop3_receive_response(sockfd, buffer, sizeof(buffer));
        printf("Server Response: %s", buffer);
    }
}

void pop3_retrieve_message(int sockfd, const char *msg_number) {
    char command[BUFFER_SIZE];
    char buffer[BUFFER_SIZE];

    // Compose the RETR command
    snprintf(command, sizeof(command), "RETR %s", msg_number);

    // Send RETR command
    pop3_send_command(sockfd, command);
    pop3_receive_response(sockfd, buffer, sizeof(buffer));
    printf("Server Response: %s", buffer);

    // Read the message content
    while (strstr(buffer, ".") == NULL) {
        pop3_receive_response(sockfd, buffer, sizeof(buffer));
        printf("%s", buffer); // Print message content
    }
}

void pop3_quit(int sockfd) {
    char buffer[BUFFER_SIZE];

    // Send QUIT command
    pop3_send_command(sockfd, "QUIT");
    pop3_receive_response(sockfd, buffer, sizeof(buffer));
    printf("Server Response: %s", buffer);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <server_ip> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *server_ip = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    // Create socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Error opening socket");
    }

    // Define server address
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    // Connect to the POP3 server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    char buffer[BUFFER_SIZE];
    pop3_receive_response(sockfd, buffer, sizeof(buffer));
    printf("Server Response: %s", buffer);

    // Login to the server
    pop3_login(sockfd, username, password);

    // List messages
    pop3_list_messages(sockfd);

    // Retrieve a specific message (for example, the first one)
    pop3_retrieve_message(sockfd, "1");

    // Quit from the session
    pop3_quit(sockfd);

    // Close the socket
    close(sockfd);
    return EXIT_SUCCESS;
}