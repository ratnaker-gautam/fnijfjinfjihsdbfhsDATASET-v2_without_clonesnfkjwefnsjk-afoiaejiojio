//Falcon2-11B DATASET v1.0 Category: Building a IMAP Client ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>

#define PORT 143

int main() {
    // Create a socket
    int socket_fd;
    struct sockaddr_in server_address;
    int addrlen = sizeof(server_address);

    // Initialize the server address structure
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(PORT);
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Create a socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        printf("Error creating socket\n");
        return 1;
    }

    // Connect to the server
    if (connect(socket_fd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        printf("Error connecting to server\n");
        close(socket_fd);
        return 1;
    }

    // Send login credentials
    char login[100];
    memset(login, 0, sizeof(login));
    strcpy(login, "username");
    send(socket_fd, login, strlen(login), 0);

    // Send password
    char password[100];
    memset(password, 0, sizeof(password));
    strcpy(password, "password");
    send(socket_fd, password, strlen(password), 0);

    // Receive response
    char response[100];
    memset(response, 0, sizeof(response));
    recv(socket_fd, response, sizeof(response), 0);

    // Print response
    printf("Response: %s\n", response);

    // Close the socket
    close(socket_fd);

    return 0;
}