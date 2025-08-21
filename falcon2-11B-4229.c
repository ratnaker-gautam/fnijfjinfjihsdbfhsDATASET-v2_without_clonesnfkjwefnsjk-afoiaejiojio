//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main(int argc, char* argv[])
{
    int server_fd, new_socket, valread;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];

    // Create socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Prepare server socket address struct
    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    serv_addr.sin_port = htons(8080);

    // Bind the server socket to a port
    if (bind(server_fd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(server_fd, 3);

    while(1) {
        new_socket = accept(server_fd, (struct sockaddr *) &cli_addr, (socklen_t *) &valread);
        if (new_socket < 0) {
            perror("ERROR on accepting");
            exit(1);
        }

        // Receive data from client
        bzero(buffer, sizeof(buffer));
        valread = recv(new_socket, buffer, sizeof(buffer), 0);
        if (valread < 0) {
            perror("ERROR reading from socket");
            exit(1);
        }

        // Send data back to client
        send(new_socket, buffer, sizeof(buffer), 0);
        close(new_socket);
    }

    return 0;
}