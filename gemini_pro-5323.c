//GEMINI-pro DATASET v1.0 Category: Client Server Application ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <pthread.h>

// Client thread function
void *client_thread(void *arg) {
    int sockfd = *(int *)arg;
    char buffer[1024];
    while (1) {
        // Receive data from the server
        int bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            printf("Connection closed by server\n");
            close(sockfd);
            break;
        }
        // Print the received data to the standard output
        printf("Received: %s", buffer);
        // Send a response to the server
        char response[] = "Hello from client";
        int bytes_sent = send(sockfd, response, sizeof(response), 0);
        if (bytes_sent <= 0) {
            printf("Failed to send response to server\n");
            close(sockfd);
            break;
        }
    }
    return NULL;
}

// Server thread function
void *server_thread(void *arg) {
    int sockfd = *(int *)arg;
    char buffer[1024];
    while (1) {
        // Receive data from the client
        int bytes_received = recv(sockfd, buffer, sizeof(buffer), 0);
        if (bytes_received <= 0) {
            printf("Connection closed by client\n");
            close(sockfd);
            break;
        }
        // Print the received data to the standard output
        printf("Received: %s", buffer);
        // Send a response to the client
        char response[] = "Hello from server";
        int bytes_sent = send(sockfd, response, sizeof(response), 0);
        if (bytes_sent <= 0) {
            printf("Failed to send response to client\n");
            close(sockfd);
            break;
        }
    }
    return NULL;
}

int main() {
    // Create a socket for the client
    int client_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (client_sockfd == -1) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Create a socket for the server
    int server_sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_sockfd == -1) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    // Bind the server socket to an address and port
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(8080);
    if (bind(server_sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections on the server socket
    if (listen(server_sockfd, 5) == -1) {
        perror("listen() failed");
        exit(EXIT_FAILURE);
    }

    // Accept an incoming connection on the server socket
    struct sockaddr_in client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    int new_sockfd = accept(server_sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
    if (new_sockfd == -1) {
        perror("accept() failed");
        exit(EXIT_FAILURE);
    }

    // Create a thread for the client
    pthread_t client_thread_id;
    int client_thread_arg = new_sockfd;
    if (pthread_create(&client_thread_id, NULL, client_thread, &client_thread_arg) != 0) {
        perror("pthread_create() failed");
        exit(EXIT_FAILURE);
    }

    // Create a thread for the server
    pthread_t server_thread_id;
    int server_thread_arg = new_sockfd;
    if (pthread_create(&server_thread_id, NULL, server_thread, &server_thread_arg) != 0) {
        perror("pthread_create() failed");
        exit(EXIT_FAILURE);
    }

    // Join the threads and wait for them to complete
    pthread_join(client_thread_id, NULL);
    pthread_join(server_thread_id, NULL);

    // Close the sockets
    close(client_sockfd);
    close(server_sockfd);

    return 0;
}