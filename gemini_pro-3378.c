//GEMINI-pro DATASET v1.0 Category: Networking ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main()
{
    // Let's set up our networking playground!
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_address_length = sizeof(client_address);

    // Opening up a communication channel with the world!
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket == -1)
    {
        printf("Oops! Something went wrong while opening the server socket!\n");
        exit(1);
    }

    // Setting up our server's address like a pro!
    server_address.sin_family = AF_INET;
    server_address.sin_port = htons(8080); // 8080 is our port of choice!
    server_address.sin_addr.s_addr = INADDR_ANY; // Welcoming connections from all corners!

    // Binding our server socket to the address like a boss!
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) == -1)
    {
        printf("Oh no! Binding the server socket didn't go as planned!\n");
        exit(1);
    }

    // Time to listen for incoming connections!
    if (listen(server_socket, 5) == -1) // We can handle up to 5 connections waiting in line!
    {
        printf("Oops! Listening for connections hit a snag!\n");
        exit(1);
    }

    printf("Woohoo! Our server is up and running, ready for action!\n");

    // Let's keep the conversation going!
    while (1)
    {
        // Accepting a connection like a champ!
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_address_length);
        if (client_socket == -1)
        {
            printf("Oh dear! Accepting a connection didn't go so well!\n");
            exit(1);
        }

        // Time to say hello to our new friend!
        char *message = "Hello from the server! It's nice to chat!\n";
        if (send(client_socket, message, strlen(message), 0) == -1)
        {
            printf("Oops! Sending our message had a little hiccup!\n");
            exit(1);
        }

        // Closing the connection gracefully when we're done!
        close(client_socket);
    }

    // Closing up shop!
    close(server_socket);

    return 0;
}