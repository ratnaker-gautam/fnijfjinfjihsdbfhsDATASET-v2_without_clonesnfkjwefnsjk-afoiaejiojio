//GEMINI-pro DATASET v1.0 Category: Networking ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

// A symphony of sockets, a dance of data and delight
int main(int argc, char *argv[]) {
    int sockfd, newsockfd;
    struct sockaddr_in servaddr, cliaddr;
    socklen_t clilen;

    // Open the curtain, let the show begin with socket()
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    // Set the stage, where the server awaits the client's call
    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(5000);
    servaddr.sin_addr.s_addr = INADDR_ANY;

    // Bind the server to its stage, a rendezvous for the network's embrace
    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    // Like a gallant suitor, the server listens for the client's approach
    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // As the client knocks, a new dance begins, a child socket takes the stage
        clilen = sizeof(cliaddr);
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &clilen);
        if (newsockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        // A waltz of data, each step a byte, harmonizing in the network's embrace
        char buffer[256];
        recv(newsockfd, buffer, sizeof(buffer), 0);

        // The server's voice, a melody of transformed words, echoes back to the client
        char reversed[strlen(buffer)];
        for (int i = strlen(buffer) - 1, j = 0; i >= 0; i--, j++) {
            reversed[j] = buffer[i];
        }
        send(newsockfd, reversed, sizeof(reversed), 0);

        // The dance concludes, the child socket releases its hold, the server waits for another waltz
        close(newsockfd);
    }

    // The curtain falls, the symphony ends, but the network's heartbeat echoes in the void
    close(sockfd);
    return EXIT_SUCCESS;
}