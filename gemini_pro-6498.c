//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>
#include <arpa/inet.h>

// The pipeweed must be provided, Watson.
#define PORT 221 // A port is like a door, except for bits. Elementary, my dear Watson.

// Elementary, my dear Watson.
int main(int argc, char *argv[]) {
    // The game's afoot!
    int sockfd, newsockfd, portno, clilen;
    char buffer[256]; // A buffer is like a notepad, for writing down clues.
    struct sockaddr_in serv_addr, cli_addr; // Addresses are like maps, they tell us where to find something.

    // We must establish a listening post, Watson.
    sockfd = socket(AF_INET, SOCK_STREAM, 0); // AF_INET is the address family, SOCK_STREAM is the socket type (TCP in this case), and 0 is the protocol (TCP by default).
    if (sockfd < 0) {
        perror("Sherlock Holmes: Error opening socket."); // Perchance we should investigate this error?
        exit(1);
    }

    // Now we must configure the listening post, Watson.
    bzero((char *) &serv_addr, sizeof(serv_addr)); // Zero out the server address structure.
    portno = PORT; // The port number is like a secret code, it tells the client where to find us.
    serv_addr.sin_family = AF_INET; // The address family is like a language, we're using IPv4 here.
    serv_addr.sin_addr.s_addr = INADDR_ANY; // The IP address is like our home address, INADDR_ANY means we're listening on all interfaces.
    serv_addr.sin_port = htons(portno); // htons() converts the port number from host byte order to network byte order.

    // Time to bind the socket to the address, Watson.
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Sherlock Holmes: Error on binding."); // Perhaps this address is already in use?
        exit(1);
    }

    // Now we must listen for clients, Watson.
    listen(sockfd, 5); // 5 is the maximum number of clients we can have waiting in the queue.

    // A client has arrived, Watson!
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen); // accept() returns a new socket descriptor for the client connection.
    if (newsockfd < 0) {
        perror("Sherlock Holmes: Error on accept."); // Perhaps the client is not worthy of our attention?
        exit(1);
    }

    // Time to communicate with the client, Watson.
    while (1) {
        bzero(buffer, 256); // Zero out the buffer before reading into it.
        int n = read(newsockfd, buffer, 255); // read() returns the number of bytes read.
        if (n < 0) {
            perror("Sherlock Holmes: Error on reading from socket."); // Perhaps the client has fled?
            exit(1);
        }

        printf("Sherlock Holmes: %s", buffer); // The client has sent us a message, let us examine it.

        // Time to respond to the client, Watson.
        bzero(buffer, 256); // Zero out the buffer before writing to it.
        const char *response = "Elementary, my dear Watson."; // Our response is quite elementary.
        n = write(newsockfd, response, strlen(response)); // write() returns the number of bytes written.
        if (n < 0) {
            perror("Sherlock Holmes: Error on writing to socket."); // Perhaps the client has lost interest?
            exit(1);
        }
    }

    // The case is closed, Watson.
    close(sockfd); // Time to clean up our listening post.
    close(newsockfd); // And close the connection to the client.
    return 0; // Elementary, my dear Watson.
}