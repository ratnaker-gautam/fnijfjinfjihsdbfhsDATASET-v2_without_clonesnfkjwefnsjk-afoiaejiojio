//GEMINI-pro DATASET v1.0 Category: Networking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

// A curious networking program

// Let's start with a port number that's as unique as a unicorn's horn
#define PORT 12345

// And a message that's as cryptic as a sphinx's riddle
#define MESSAGE "What is the sound of one hand clapping?"

int main(int argc, char **argv)
{
    // First, we'll summon a socket, like a genie from a bottle
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1)
    {
        // If the socket creation fails, let's throw a tantrum like a spoiled child
        perror("socket()");
        exit(EXIT_FAILURE);
    }

    // Now, let's create a rendezvous point for our socket
    struct sockaddr_in addr;
    memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    // Let's bind our socket to the port, like a ship to its anchor
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *)&addr, sizeof(addr)) == -1)
    {
        // If binding fails, let's sulk like a rejected lover
        perror("bind()");
        exit(EXIT_FAILURE);
    }

    // Now, let's prepare to listen for incoming connections, like a spider waiting for its prey
    if (listen(sockfd, 5) == -1)
    {
        // If listening fails, let's scream like a banshee
        perror("listen()");
        exit(EXIT_FAILURE);
    }

    // The stage is set, and we're ready for the grand performance
    while (1)
    {
        // Let's wait for a client to come knocking, like a lonely heart waiting for its soulmate
        struct sockaddr_in client_addr;
        socklen_t client_addr_len = sizeof(client_addr);
        int clientfd = accept(sockfd, (struct sockaddr *)&client_addr, &client_addr_len);
        if (clientfd == -1)
        {
            // If accept fails, let's shake our fist at the world like a frustrated child
            perror("accept()");
            continue;
        }

        // A client has arrived! Let's shower them with our cryptic message
        if (send(clientfd, MESSAGE, strlen(MESSAGE), 0) == -1)
        {
            // If sending fails, let's cry like a baby
            perror("send()");
            close(clientfd);
            continue;
        }

        // Our message has been sent, and our task is done. Let's bid farewell to our client
        close(clientfd);
    }

    // The curtain falls, and our performance is over. Time to pack up and go home
    close(sockfd);
    exit(EXIT_SUCCESS);
}