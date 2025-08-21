//GPT-4o-mini DATASET v1.0 Category: Building a POP3 Client ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define POP3_PORT 110
#define MAX_BUFF 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

void send_command(int socket_fd, const char *command, char *response) {
    if (send(socket_fd, command, strlen(command), 0) < 0) {
        error("Error sending command");
    }
    if (recv(socket_fd, response, MAX_BUFF - 1, 0) < 0) {
        error("Error receiving response");
    }
    response[MAX_BUFF - 1] = '\0';  // Ensure null-termination
}

void connect_to_pop3_server(const char *server, const char *username, const char *password) {
    int socket_fd;
    struct sockaddr_in server_addr;
    char command[MAX_BUFF], response[MAX_BUFF];

    // Create socket
    if ((socket_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("Error creating socket");
    }

    // Set up the server address struct
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(POP3_PORT);

    // Convert IP address from text to binary form
    if (inet_pton(AF_INET, server, &server_addr.sin_addr) <= 0) {
        error("Invalid address or Address not supported");
    }

    // Connect to POP3 server
    if (connect(socket_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("Connection failed");
    }

    // Receive server greeting
    recv(socket_fd, response, MAX_BUFF - 1, 0);
    printf("Server: %s\n", response);

    // Send USER command
    snprintf(command, sizeof(command), "USER %s\r\n", username);
    send_command(socket_fd, command, response);
    printf("Response: %s\n", response);

    // Send PASS command
    snprintf(command, sizeof(command), "PASS %s\r\n", password);
    send_command(socket_fd, command, response);
    printf("Response: %s\n", response);

    // Send LIST command
    send_command(socket_fd, "LIST\r\n", response);
    printf("Response: %s\n", response);

    // Parse LIST response to get number of messages
    char *ptr = strtok(response, "\r\n");
    while (ptr != NULL) {
        printf("Message: %s\n", ptr);
        ptr = strtok(NULL, "\r\n");
    }

    // Send QUIT command
    send_command(socket_fd, "QUIT\r\n", response);
    printf("Response: %s\n", response);

    // Close the socket
    close(socket_fd);
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        fprintf(stderr, "Usage: %s <pop3_server> <username> <password>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    const char *pop3_server = argv[1];
    const char *username = argv[2];
    const char *password = argv[3];

    connect_to_pop3_server(pop3_server, username, password);

    return 0;
}