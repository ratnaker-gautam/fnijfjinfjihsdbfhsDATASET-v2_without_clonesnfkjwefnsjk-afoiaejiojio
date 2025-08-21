//MISTRAL-7B DATASET v1.0 Category: TCP/IP Programming ; Style: Sherlock Holmes
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

char quotes[10][100] = {
    "It is a capital mistake to theorize before one has data. Insensibly one begins to twist facts to suit theories, instead of theories to suit facts.",
    "You see, but you do not observe. The distinction is clear.",
    "My mind is like a racing engine, and I need to leave the garage and hit the track.",
    "It is a capital mistake to theorize before one has data. Insensibly one begins to twist facts to suit theories, instead of theories to suit facts.",
    "I cannot guess. It is a very irresponsible way to behave, but I cannot help it. Call me irrational, but I must be true to myself.",
    "There is nothing more deceptive than an obvious fact.",
    "Once you eliminate the impossible, whatever remains, no matter how improbable, must be the truth.",
    "I see a little something in your eye that tells me you are not all that you seem.",
    "When you have eliminated the impossible, whatever remains, however improbable, must be the truth.",
    "You see, I have the gift of applying words to things, the gift of making objective descriptions, and I am not afraid of far places."
};

int main() {
    int server_fd, new_socket, valread;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE] = {0};

    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Setting up the address structure
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Attaching socket to the port
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        // Accepting an incoming connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // Reading data from client and sending Sherlock Holmes quotes in response
        valread = read(new_socket, buffer, BUFFER_SIZE);
        if (valread == 0) {
            // No more data was read, probably closed the connection
            printf("Client disconnected\n");
            fclose(new_socket);
            continue;
        }

        printf("Received request: %s\n", buffer);

        // Generating a random quote index
        int quote_index = rand() % 10;

        // Sending the quote to the client
        send(new_socket, quotes[quote_index], strlen(quotes[quote_index]), 0);
        printf("Sent quote: %s\n", quotes[quote_index]);

        // Closing the connection
        close(new_socket);
    }

    return 0;
}