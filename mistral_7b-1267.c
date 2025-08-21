//MISTRAL-7B DATASET v1.0 Category: Networking ; Style: imaginative
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <time.h>
#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int sockfd, new_sockfd, client_sockfd;
    struct sockaddr_in address, client_address;
    int opt = 1;
    int addrlen = sizeof(struct sockaddr_in);
    char buffer[BUFFER_SIZE] = {0};
    char welcome_message[] = "Welcome to Mystic Garden, where the flowers bloom with magic!\n";
    char flower_message[] = "A magical flower has bloomed for you!\n";
    char unknown_message[] = "A strange energy emanates from the garden...\n";

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Prepare the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 3) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Mystic Garden server started on port %d\n", PORT);

    // Accept an incoming connection
    if ((new_sockfd = accept(sockfd, (struct sockaddr *)&client_address, &addrlen)) < 0) {
        perror("accept failed");
        exit(EXIT_FAILURE);
    }

    // Send a welcome message to the client
    send(new_sockfd, welcome_message, strlen(welcome_message), 0);

    // Generate random magical events for the client
    while (1) {
        int random_number = rand() % 3;
        if (random_number == 0) {
            send(new_sockfd, flower_message, strlen(flower_message), 0);
        } else if (random_number == 1) {
            send(new_sockfd, unknown_message, strlen(unknown_message), 0);
        }

        // Wait for a response from the client
        int n = recv(new_sockfd, buffer, BUFFER_SIZE, 0);
        if (n <= 0) {
            break;
        }

        printf("Client said: %s", buffer);
    }

    // Close the client socket
    close(client_sockfd);

    // Close the server socket
    close(sockfd);

    return 0;
}