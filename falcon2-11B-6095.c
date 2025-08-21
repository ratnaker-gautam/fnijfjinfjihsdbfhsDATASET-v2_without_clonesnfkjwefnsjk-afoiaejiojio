//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 143
#define SERVER_HOST "imap.example.com"
#define USER "username"
#define PASSWORD "password"

int main(int argc, char **argv) {
    int socket_fd, n;
    struct sockaddr_in server_addr;
    int server_addr_size;

    // Initialize socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        fprintf(stderr, "Error: Failed to create socket\n");
        exit(EXIT_FAILURE);
    }

    // Set up server address and size
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr_size = sizeof(server_addr);

    // Connect to the server
    if (connect(socket_fd, (struct sockaddr *) &server_addr, server_addr_size) < 0) {
        fprintf(stderr, "Error: Failed to connect to server\n");
        exit(EXIT_FAILURE);
    }

    // Send the login command
    char command[1024] = "AUTHENTICATE LOGIN";
    n = send(socket_fd, command, strlen(command), 0);
    if (n < 0) {
        fprintf(stderr, "Error: Failed to send login command\n");
        exit(EXIT_FAILURE);
    }

    // Receive and print the server response
    char response[1024];
    n = recv(socket_fd, response, sizeof(response), 0);
    if (n < 0) {
        fprintf(stderr, "Error: Failed to receive server response\n");
        exit(EXIT_FAILURE);
    }
    printf("Server response: %s\n", response);

    // Send the username and password
    char username[1024] = USER;
    char password[1024] = PASSWORD;
    strcpy(command, "AUTHENTICATE ");
    strcat(command, username);
    strcat(command, " ");
    strcat(command, password);
    n = send(socket_fd, command, strlen(command), 0);
    if (n < 0) {
        fprintf(stderr, "Error: Failed to send username and password\n");
        exit(EXIT_FAILURE);
    }

    // Receive and print the server response
    n = recv(socket_fd, response, sizeof(response), 0);
    if (n < 0) {
        fprintf(stderr, "Error: Failed to receive server response\n");
        exit(EXIT_FAILURE);
    }
    printf("Server response: %s\n", response);

    // List the available mailboxes
    char mailbox_list_command[1024] = "LIST \"\" \"\"";
    n = send(socket_fd, mailbox_list_command, strlen(mailbox_list_command), 0);
    if (n < 0) {
        fprintf(stderr, "Error: Failed to send mailbox list command\n");
        exit(EXIT_FAILURE);
    }

    // Receive and print the server response
    n = recv(socket_fd, response, sizeof(response), 0);
    if (n < 0) {
        fprintf(stderr, "Error: Failed to receive server response\n");
        exit(EXIT_FAILURE);
    }
    printf("Server response: %s\n", response);

    // Close the socket
    close(socket_fd);
    return 0;
}