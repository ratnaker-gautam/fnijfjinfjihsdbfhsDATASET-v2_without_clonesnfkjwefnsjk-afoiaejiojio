//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: romantic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define SERVER_PORT 110
#define MAX_MESSAGE 1024

int main() {
    int socket_fd;
    struct sockaddr_in server_addr;
    char message[MAX_MESSAGE];
    char reply[MAX_MESSAGE];

    // Create socket
    socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd == -1) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    // Prepare server address structure
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Connect to the POP3 server
    if (connect(socket_fd, (struct sockaddr*)&server_addr, sizeof(server_addr)) == -1) {
        perror("Error connecting to server");
        exit(EXIT_FAILURE);
    }

    // Send username and password
    printf("Enter username: ");
    fgets(message, MAX_MESSAGE, stdin);
    message[strcspn(message, "\n")] = '\0';
    printf("Enter password: ");
    fgets(message, MAX_MESSAGE, stdin);
    message[strcspn(message, "\n")] = '\0';
    send(socket_fd, message, strlen(message), 0);

    // Get response from the server
    recv(socket_fd, reply, MAX_MESSAGE, 0);
    printf("Response from server: %s\n", reply);

    // Close the connection
    close(socket_fd);

    return 0;
}