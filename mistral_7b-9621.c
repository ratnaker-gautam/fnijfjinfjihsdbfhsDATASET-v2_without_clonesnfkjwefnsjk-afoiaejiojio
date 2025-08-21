//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, new_sockfd, client_sockfd;
    struct sockaddr_in address, client_address;
    int opt = 1, addrlen = sizeof(struct sockaddr_in);
    char buffer[BUFFER_SIZE];
    char *welcome = "WELCOME TO THE SILLY TCP/IP SERVER!\n";
    char *got_it = "GOT IT! I'M A SILLY TCP/IP SERVER!\n";

    // Initialize socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt failed");
        exit(EXIT_FAILURE);
    }

    // Set up the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening for connections
    listen(sockfd, 3);

    printf("%s\n", welcome);

    while (1) {
        // Accept a new connection
        new_sockfd = accept(sockfd, (struct sockaddr *)&client_address, (socklen_t*)&addrlen);
        if (new_sockfd < 0) {
            perror("accept failed");
            continue;
        }

        client_sockfd = new_sockfd;

        // Send a silly message to the client
        send(client_sockfd, got_it, strlen(got_it), 0);

        // Receive a message from the client
        recv(client_sockfd, buffer, BUFFER_SIZE, 0);

        // Send a silly response back to the client
        if (strcmp(buffer, "I LOVE YOUR SILLY TCP/IP SERVER!") == 0) {
            send(client_sockfd, "I KNEW YOU WOULD SAY THAT! HAHA!\n", strlen("I KNEW YOU WOULD SAY THAT! HAHA!\n"), 0);
        } else {
            send(client_sockfd, "SILLY YOU! TRY AGAIN!\n", strlen("SILLY YOU! TRY AGAIN!\n"), 0);
        }

        close(client_sockfd);
    }

    close(sockfd);
    return 0;
}