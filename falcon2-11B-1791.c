//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>

void error(const char *msg)
{
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[])
{
    int server_fd, new_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        error("ERROR opening socket");

    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0)
        error("ERROR on binding");

    listen(server_fd, 5);

    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *) &client_addr, &addrlen)) < 0)
            error("ERROR on accepting");

        char buffer[256];
        int bytes_read = read(new_socket, buffer, sizeof(buffer) - 1);
        buffer[bytes_read] = '\0';

        if (bytes_read > 0) {
            printf("Received: %s\n", buffer);
            write(new_socket, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\nHello, World!", 75);
        }

        close(new_socket);
    }

    close(server_fd);
    return 0;
}