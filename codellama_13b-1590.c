//Code Llama-13B DATASET v1.0 Category: TCP/IP Programming ; Style: scalable
// scalable TCP/IP programming example
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

// global variables
int sockfd, new_fd;
struct sockaddr_in server_addr, client_addr;
socklen_t client_len = sizeof(client_addr);

// function to handle new client connection
void handle_client(int new_fd) {
    char buf[1024];
    int n;
    while ((n = read(new_fd, buf, 1024)) > 0) {
        // echo message back to client
        write(new_fd, buf, n);
    }
    close(new_fd);
}

int main(int argc, char *argv[]) {
    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // configure socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8000);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // bind socket to address
    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    // listen for incoming connections
    listen(sockfd, 5);

    while (1) {
        // accept new client connection
        new_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);

        // handle new client connection in separate thread
        handle_client(new_fd);
    }

    // close socket
    close(sockfd);

    return 0;
}