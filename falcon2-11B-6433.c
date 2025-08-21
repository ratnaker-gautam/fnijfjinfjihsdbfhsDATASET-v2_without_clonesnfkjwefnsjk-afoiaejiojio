//Falcon2-11B DATASET v1.0 Category: Networking ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <netdb.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define SERVER_PORT 8080

// A structure to hold the client's address information.
struct sockaddr_in client_address;

// Function to handle new connections.
void handle_new_connection(int sockfd, int client_len) {
    // Accept the connection.
    bzero((char *)&client_address, sizeof(client_address));
    client_address.sin_family = AF_INET;
    client_address.sin_port = htons(SERVER_PORT);
    client_address.sin_addr.s_addr = INADDR_ANY;
    if (bind(sockfd, (struct sockaddr *)&client_address, sizeof(client_address)) < 0) {
        perror("bind() error");
        exit(1);
    }
    if (listen(sockfd, 5) < 0) {
        perror("listen() error");
        exit(1);
    }
    if ((client_len = accept(sockfd, (struct sockaddr *)&client_address, &client_len)) < 0) {
        perror("accept() error");
        exit(1);
    }
    // Print a message for each new connection.
    printf("New connection from %s:%d\n", inet_ntoa(client_address.sin_addr), ntohs(client_address.sin_port));
    // Close the connection.
    close(client_len);
}

// Main function.
int main(int argc, char *argv[]) {
    // Create a socket.
    int sockfd;
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket() error");
        exit(1);
    }
    // Set the socket to reuse the address.
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &(int){1}, sizeof(int)) < 0) {
        perror("setsockopt() error");
        exit(1);
    }
    // Create a server socket.
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(SERVER_PORT);
    if (bind(sockfd, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("bind() error");
        exit(1);
    }
    // Listen for incoming connections.
    if (listen(sockfd, 5) < 0) {
        perror("listen() error");
        exit(1);
    }
    while (1) {
        // Create a thread to handle new connections.
        pthread_t thread_id;
        if (pthread_create(&thread_id, NULL, handle_new_connection, sockfd, sizeof(client_address))!= 0) {
            perror("pthread_create() error");
            exit(1);
        }
        // Wait for the thread to complete.
        pthread_join(thread_id, NULL);
    }
    // Close the socket.
    close(sockfd);
    return 0;
}