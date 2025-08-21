//GEMINI-pro DATASET v1.0 Category: Networking ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>

// Let's create a cheerful network server, shall we?
int main() {
    // Step 1: Set up our listening socket like a happy little sunflower!
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed, boo!");
        exit(EXIT_FAILURE);
    }

    // Step 2: Bind our server to a specific port like a friendly butterfly fluttering by!
    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    // Choose a port that makes you happy, like 3001 because it's the number of sunflowers in a sunflower field!
    server_addr.sin_port = htons(3001);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed, bummer!");
        exit(EXIT_FAILURE);
    }

    // Step 3: Time to listen like an excited puppy wagging its tail!
    if (listen(sockfd, 5) < 0) { // 5 is the maximum number of pending connections, let's keep it playful!
        perror("Listen failed, oh no!");
        exit(EXIT_FAILURE);
    }
    
    printf("Server is up and running! Let's dance with some clients! 💃🕺\n");

    // Step 4: Let's get ready to boogie!
    while (1) {
        // Accept incoming connections like a warm and welcoming host!
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int client_sockfd = accept(sockfd, (struct sockaddr *) &client_addr, &client_addr_len);
        if (client_sockfd < 0) {
            perror("Accept failed, oh dear!");
            exit(EXIT_FAILURE);
        }

        // Once we have a client, let's chat!
        char buffer[1024];
        ssize_t recv_size;
        while ((recv_size = recv(client_sockfd, buffer, sizeof(buffer), 0)) > 0) {
            // We got something from the client! Let's show it off!
            printf("Client says: %s", buffer);

            // Time to spread joy with our response!
            strcpy(buffer, "You got it, sunshine! 🌞");
            if (send(client_sockfd, buffer, strlen(buffer), 0) < 0) {
                perror("Send failed, oh noes!");
                exit(EXIT_FAILURE);
            }
        }

        // If we reach here, it means the client has left. Let's say goodbye with a smile!
        printf("Client disconnected. Farewell, my friend! 👋\n");

        // Close the client socket and keep the party going!
        close(client_sockfd);
    }

    // The party's over, but let's clean up like responsible adults!
    close(sockfd);
    return EXIT_SUCCESS;
}