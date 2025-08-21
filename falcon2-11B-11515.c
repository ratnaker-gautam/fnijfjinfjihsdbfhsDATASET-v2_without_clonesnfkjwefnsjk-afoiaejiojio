//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Initialize socket and connect to POP3 server
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0) {
        perror("socket");
        return 1;
    }

    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(110); // Default POP3 port
    server_address.sin_addr.s_addr = inet_addr("localhost"); // Localhost for testing

    int connect_result = connect(socket_fd, (struct sockaddr*)&server_address, sizeof(server_address));
    if (connect_result < 0) {
        perror("connect");
        return 1;
    }

    // Send POP3 command to authenticate
    char command[100] = "USER username\r\n"; // Replace "username" with your actual username
    send(socket_fd, command, strlen(command), 0);

    // Receive and print response
    char response[100];
    int num_bytes_read = recv(socket_fd, response, sizeof(response), 0);
    printf("Server response: %s\n", response);

    // Send POP3 command to select inbox
    command[0] = 'A'; // ASCII code for "A"
    send(socket_fd, command, strlen(command), 0);

    // Receive and print response
    num_bytes_read = recv(socket_fd, response, sizeof(response), 0);
    printf("Server response: %s\n", response);

    // Send POP3 command to download messages
    command[0] = 'R'; // ASCII code for "R"
    send(socket_fd, command, strlen(command), 0);

    // Receive and print response
    num_bytes_read = recv(socket_fd, response, sizeof(response), 0);
    printf("Server response: %s\n", response);

    // Close the socket
    close(socket_fd);

    return 0;
}