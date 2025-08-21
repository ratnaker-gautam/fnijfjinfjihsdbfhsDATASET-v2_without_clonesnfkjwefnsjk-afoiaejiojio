//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define POP3_PORT 110
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void send_command(int sockfd, const char *cmd) {
    write(sockfd, cmd, strlen(cmd));
    write(sockfd, "\r\n", 2);
}

void read_response(int sockfd) {
    char buffer[BUFFER_SIZE];
    int n;
    while ((n = read(sockfd, buffer, sizeof(buffer) - 1)) > 0) {
        buffer[n] = '\0';
        printf("%s", buffer);
        if (buffer[0] == '+') {
            break;
        }
    }
}

void authenticate(int sockfd, const char *username, const char *password) {
    char command[BUFFER_SIZE];
    
    // Sending USER command
    snprintf(command, sizeof(command), "USER %s", username);
    send_command(sockfd, command);
    read_response(sockfd);

    // Sending PASS command
    snprintf(command, sizeof(command), "PASS %s", password);
    send_command(sockfd, command);
    read_response(sockfd);
}

void list_messages(int sockfd) {
    send_command(sockfd, "LIST");
    read_response(sockfd);
}

void retrieve_message(int sockfd, const char *msg_number) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "RETR %s", msg_number);
    send_command(sockfd, command);
    read_response(sockfd);
}

void delete_message(int sockfd, const char *msg_number) {
    char command[BUFFER_SIZE];
    snprintf(command, sizeof(command), "DELE %s", msg_number);
    send_command(sockfd, command);
    read_response(sockfd);
}

void quit_pop3(int sockfd) {
    send_command(sockfd, "QUIT");
    read_response(sockfd);
}

int main(int argc, char **argv) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <hostname> <username> <password>\n", argv[0]);
        exit(1);
    }

    const char *hostname = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    int sockfd;
    struct sockaddr_in server_addr;

    // Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Failed to create socket");
    }

    // Setup server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);
    if (inet_pton(AF_INET, hostname, &server_addr.sin_addr) <= 0) {
        error("Invalid address/ Address not supported");
    }

    // Connect to the POP3 server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    // Read server response
    read_response(sockfd);

    // Authenticate to the POP3 server
    authenticate(sockfd, username, password);

    // List all messages
    list_messages(sockfd);
    
    // Prompt to retrieve a specific message
    char msg_number[4];
    printf("\nEnter the message number to retrieve: ");
    fgets(msg_number, sizeof(msg_number), stdin);
    msg_number[strcspn(msg_number, "\n")] = 0;  // Remove newline character
    retrieve_message(sockfd, msg_number);

    // Prompt to delete a specific message
    printf("\nEnter the message number to delete: ");
    fgets(msg_number, sizeof(msg_number), stdin);
    msg_number[strcspn(msg_number, "\n")] = 0;  // Remove newline character
    delete_message(sockfd, msg_number);

    // Quit the POP3 session
    quit_pop3(sockfd);

    close(sockfd);
    return 0;
}