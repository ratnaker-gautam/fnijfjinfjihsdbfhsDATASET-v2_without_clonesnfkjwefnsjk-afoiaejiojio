//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

void error(const char *msg) {
    perror(msg);
    exit(1);
}

void handle_client(int sockfd, char *buffer, int buffer_size) {
    int bytes_read;
    while ((bytes_read = read(sockfd, buffer, buffer_size)) > 0) {
        printf("Received: %s\n", buffer);
        write(sockfd, "HTTP/1.1 200 OK\r\n\r\nHello, World!", 40);
        printf("Sent: %s\n", buffer);
    }
    close(sockfd);
}

int main(int argc, char *argv[]) {
    int listen_fd, conn_fd;
    int sockaddr_len = sizeof(struct sockaddr_in);
    struct sockaddr_in server;
    char buffer[1024];
    int buffer_size = sizeof(buffer);
    int port = 8080;

    // Create a socket for the server
    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        error("ERROR opening socket");
    }

    // Set up the server address information
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(port);

    // Bind the socket to the address information
    if (bind(listen_fd, (struct sockaddr *)&server, sockaddr_len) < 0) {
        error("ERROR on binding");
    }

    // Start listening on the socket
    if (listen(listen_fd, 5) < 0) {
        error("ERROR on listening");
    }

    printf("Simple Web Server running on port %d...\n", port);

    while (1) {
        conn_fd = accept(listen_fd, (struct sockaddr *)&server, (socklen_t*)&sockaddr_len);
        if (conn_fd < 0) {
            error("ERROR on accepting");
        }
        handle_client(conn_fd, buffer, buffer_size);
    }

    close(listen_fd);

    return 0;
}