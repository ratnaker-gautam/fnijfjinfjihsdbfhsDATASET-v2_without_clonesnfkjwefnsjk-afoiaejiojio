//Falcon2-11B DATASET v1.0 Category: TCP/IP Programming ; Style: recursive
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    // Create a socket
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (socket_fd < 0)
    {
        perror("socket");
        return -1;
    }

    // Create an address structure
    struct sockaddr_in server_address;
    memset(&server_address, 0, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(5000);
    server_address.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to the server
    if (connect(socket_fd, (struct sockaddr*)&server_address, sizeof(server_address)) < 0)
    {
        perror("connect");
        return -1;
    }

    // Send a message to the server
    char message[] = "Hello, server!";
    send(socket_fd, message, sizeof(message), 0);

    // Receive a response from the server
    char response[1024];
    int bytes_received = recv(socket_fd, response, sizeof(response), 0);
    if (bytes_received <= 0)
    {
        perror("recv");
        return -1;
    }

    // Print the response
    printf("Received: %s\n", response);

    // Close the socket
    close(socket_fd);

    return 0;
}