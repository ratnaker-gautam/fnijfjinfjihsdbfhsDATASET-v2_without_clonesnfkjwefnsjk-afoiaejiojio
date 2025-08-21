//Falcon-180B DATASET v1.0 Category: Interprocess communication ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <errno.h>
#include <string.h>

#define MY_SOCKET_PATH "/tmp/my_socket"
#define MAX_LINE_LENGTH 1024

int main()
{
    int sfd, cfd;
    struct sockaddr_un server_addr, client_addr;
    int addr_size;
    char buffer[MAX_LINE_LENGTH];

    // Create socket
    sfd = socket(AF_UNIX, SOCK_STREAM, 0);
    if (sfd == -1)
    {
        printf("Error creating socket\n");
        exit(1);
    }

    // Set socket options
    int opt = 1;
    setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, MY_SOCKET_PATH);

    // Bind socket to address
    if (bind(sfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        printf("Error binding socket\n");
        exit(1);
    }

    // Start listening for connections
    if (listen(sfd, 5) == -1)
    {
        printf("Error listening\n");
        exit(1);
    }

    printf("Server is listening...\n");

    // Accept connection
    addr_size = sizeof(client_addr);
    cfd = accept(sfd, (struct sockaddr *)&client_addr, &addr_size);
    if (cfd == -1)
    {
        printf("Error accepting connection\n");
        exit(1);
    }

    printf("Connection accepted\n");

    // Send message to client
    strcpy(buffer, "Romeo, Romeo! Wherefore art thou Romeo?\n");
    send(cfd, buffer, strlen(buffer), 0);

    // Receive message from client
    memset(buffer, 0, MAX_LINE_LENGTH);
    recv(cfd, buffer, MAX_LINE_LENGTH, 0);
    printf("Received message: %s\n", buffer);

    // Close sockets
    close(sfd);
    close(cfd);

    return 0;
}