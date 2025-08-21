//GEMINI-pro DATASET v1.0 Category: Networking ; Style: expert-level
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>

// A custom struct to represent a client connection
typedef struct client_connection {
    int sockfd;
    struct sockaddr_in addr;
    socklen_t addr_len;
} client_connection;

// A function to create a new client connection
client_connection* create_client_connection(int sockfd, struct sockaddr_in addr, socklen_t addr_len) {
    client_connection* conn = malloc(sizeof(client_connection));
    if (conn == NULL) {
        perror("malloc");
        return NULL;
    }
    conn->sockfd = sockfd;
    conn->addr = addr;
    conn->addr_len = addr_len;
    return conn;
}

// A function to close a client connection
void close_client_connection(client_connection* conn) {
    close(conn->sockfd);
    free(conn);
}

// A function to handle a client connection
void handle_client_connection(client_connection* conn) {
    // Read data from the client
    char buffer[1024];
    int n = read(conn->sockfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("read");
        close_client_connection(conn);
        return;
    }

    // Process the data from the client
    // ...

    // Write data to the client
    char response[] = "Hello, world!\n";
    n = write(conn->sockfd, response, sizeof(response));
    if (n < 0) {
        perror("write");
        close_client_connection(conn);
        return;
    }

    // Close the client connection
    close_client_connection(conn);
}

// The main function
int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return EXIT_FAILURE;
    }

    // Bind the socket to an address
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Accept incoming connections
    while (1) {
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sockfd = accept(sockfd, (struct sockaddr*)&client_addr, &client_addr_len);
        if (client_sockfd < 0) {
            perror("accept");
            continue;
        }

        // Create a new client connection
        client_connection* conn = create_client_connection(client_sockfd, client_addr, client_addr_len);
        if (conn == NULL) {
            continue;
        }

        // Handle the client connection in a separate thread
        pthread_t thread;
        if (pthread_create(&thread, NULL, (void* (*)(void*))handle_client_connection, conn) != 0) {
            perror("pthread_create");
            close_client_connection(conn);
            continue;
        }

        // Detach the thread so that it does not need to be joined
        pthread_detach(thread);
    }

    // Close the socket
    close(sockfd);

    return EXIT_SUCCESS;
}