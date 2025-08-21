//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 6666 // The port number to listen on

// Function to handle incoming connections
void handle_connection(int sockfd) {
    // Receive the message from the client
    char buffer[1024];
    int n = recv(sockfd, buffer, sizeof(buffer), 0);
    if (n <= 0) {
        // Error or connection closed by client
        perror("recv()");
        close(sockfd);
        return;
    }

    // Print the message from the client
    printf("Received: %s\n", buffer);

    // Send a response back to the client
    char response[] = "Welcome to the Cyberpunk Matrix!";
    n = send(sockfd, response, sizeof(response), 0);
    if (n < 0) {
        // Error sending response
        perror("send()");
        close(sockfd);
        return;
    }

    // Close the connection
    close(sockfd);
}

int main() {
    // Create a socket
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket()");
        return EXIT_FAILURE;
    }

    // Set up the server address
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind()");
        close(sockfd);
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("listen()");
        close(sockfd);
        return EXIT_FAILURE;
    }

    printf("Server listening on port %d\n", PORT);

    // Main loop: accept incoming connections and handle them
    while (1) {
        // Accept an incoming connection
        int newsockfd = accept(sockfd, NULL, NULL);
        if (newsockfd < 0) {
            perror("accept()");
            continue;
        }

        // Create a new thread to handle the connection
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, (void *) handle_connection, (void *) newsockfd);
    }

    // Close the server socket
    close(sockfd);

    return EXIT_SUCCESS;
}