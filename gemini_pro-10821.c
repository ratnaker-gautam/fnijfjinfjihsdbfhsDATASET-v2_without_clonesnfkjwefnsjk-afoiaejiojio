//GEMINI-pro DATASET v1.0 Category: Networking ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    // Let's pretend we're a server hosting a grand party!
    int server_socket;
    struct sockaddr_in server_address;
    int client_socket;
    struct sockaddr_in client_address;
    socklen_t client_address_size;

    // Opening the doors to our fancy server!
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1) {
        perror("Socket creation failed. Oh no, the party's canceled!");
        return EXIT_FAILURE;
    }

    // Setting up the party address
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(12345); // Come join us on port 12345!

    // Binding our server to the party address
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1) {
        perror("Bind failed. Looks like our party decorations fell flat!");
        return EXIT_FAILURE;
    }

    // Getting ready to welcome guests!
    if (listen(server_socket, 5) == -1) {
        perror("Listen failed. Oh no, the bouncer's not letting anyone in!");
        return EXIT_FAILURE;
    }

    printf("The party's on! Waiting for our first guest...\n");

    // Time to greet our first guest!
    client_address_size = sizeof(client_address);
    client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_size);
    if (client_socket == -1) {
        perror("Accept failed. Someone crashed the party gate!");
        return EXIT_FAILURE;
    }

    // Let's chat with our guest!
    char message[1024];
    int bytes_received;
    while (1) {
        // Waiting for our guest to say something
        bytes_received = recv(client_socket, message, sizeof(message), 0);
        if (bytes_received == -1) {
            perror("Receive failed. Looks like our guest left the party early!");
            break;
        } else if (bytes_received == 0) {
            printf("Our guest has gone silent. Time to wrap up the party!\n");
            break;
        }

        // Time for some witty repartee!
        if (strcmp(message, "Hello, server!") == 0) {
            strcpy(message, "Greetings, party-goer! Welcome to the shindig!");
        } else if (strcmp(message, "Is the party still going on?") == 0) {
            strcpy(message, "Of course! The party's just getting started!");
        } else if (strcmp(message, "I'm having a blast!") == 0) {
            strcpy(message, "We're glad you're enjoying yourself! Dance like nobody's watching!");
        } else if (strcmp(message, "Can I bring a plus one?") == 0) {
            strcpy(message, "As long as they're not a party pooper! The more, the merrier!");
        } else {
            strcpy(message, "Sorry, I didn't catch that. Could you repeat that?");
        }

        // Sending our witty response back to the guest
        if (send(client_socket, message, strlen(message), 0) == -1) {
            perror("Send failed. Our guest's ears must be clogged!");
            break;
        }
    }

    // Closing the doors after the party
    close(client_socket);
    close(server_socket);

    printf("The party's over. Thanks for stopping by!\n");
    return EXIT_SUCCESS;
}