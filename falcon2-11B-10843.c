//Falcon2-11B DATASET v1.0 Category: Email Client ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char* argv[]) {
    // First, let's create a TCP socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        printf("Failed to create socket\n");
        return -1;
    }

    // Prepare the server address and port
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080); // Port for the mail server
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // IP address for the mail server

    // Connect to the server
    if (connect(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        printf("Connection failed\n");
        return -1;
    }

    // Send a login request to the server
    char username[100];
    char password[100];
    strcpy(username, "user1");
    strcpy(password, "password1");

    send(socket_fd, username, sizeof(username), 0);
    send(socket_fd, password, sizeof(password), 0);

    // Receive the response from the server
    char response[100];
    if (recv(socket_fd, response, sizeof(response), 0) < 0) {
        printf("Error receiving response\n");
        return -1;
    }

    // Print the response
    printf("Response from server: %s\n", response);

    // Close the socket
    close(socket_fd);

    return 0;
}