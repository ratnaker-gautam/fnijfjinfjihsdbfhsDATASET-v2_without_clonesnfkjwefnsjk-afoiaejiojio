//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: unmistakable
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>

// Create a TCP socket
int create_tcp_socket() {
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }
    return sockfd;
}

// Bind the socket to an address and port
void bind_socket(int sockfd, struct sockaddr_in *addr) {
    if (bind(sockfd, (struct sockaddr *)addr, sizeof(*addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }
}

// Listen for incoming connections
void listen_for_connections(int sockfd) {
    if (listen(sockfd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }
}

// Accept an incoming connection
int accept_connection(int sockfd) {
    int newsockfd;
    struct sockaddr_in cliaddr;
    socklen_t clilen = sizeof(cliaddr);
    if ((newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen)) == -1) {
        perror("accept");
        exit(EXIT_FAILURE);
    }
    return newsockfd;
}

// Send data to a client
void send_data(int sockfd, char *data, size_t len) {
    if (send(sockfd, data, len, 0) == -1) {
        perror("send");
        exit(EXIT_FAILURE);
    }
}

// Receive data from a client
ssize_t receive_data(int sockfd, char *buf, size_t len) {
    return recv(sockfd, buf, len, 0);
}

// Close a socket
void close_socket(int sockfd) {
    if (close(sockfd) == -1) {
        perror("close");
        exit(EXIT_FAILURE);
    }
}

int main() {
    // Create a TCP socket
    int sockfd = create_tcp_socket();

    // Bind the socket to an address and port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;
    bind_socket(sockfd, &addr);

    // Listen for incoming connections
    listen_for_connections(sockfd);

    // Accept an incoming connection
    int newsockfd = accept_connection(sockfd);

    // Send data to the client
    char *data = "Hello, world!";
    send_data(newsockfd, data, strlen(data));

    // Receive data from the client
    char buf[256];
    ssize_t len = receive_data(newsockfd, buf, sizeof(buf));

    // Print the data received from the client
    printf("Received data from the client: %s", buf);

    // Close the sockets
    close_socket(newsockfd);
    close_socket(sockfd);

    return 0;
}