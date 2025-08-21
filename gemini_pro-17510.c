//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Welcome banner
void banner() {
    printf("*******************************************************************************\n");
    printf("* Welcome to the Socket Programming Adventure - Get Ready for a Wild Ride!       *\n");
    printf("*                                                                             *\n");
    printf("* This program demonstrates the wonders of socket programming, allowing you to     *\n");
    printf("* connect computers and exchange secret messages like a true master spy.          *\n");
    printf("*******************************************************************************\n");
}

// Error handling function
void error(char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

// Main function - the heart of our program
int main(int argc, char *argv[]) {
    
    banner();
    
    // Let's set up our secret lair - the server
    int sockfd, newsockfd, portno;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;

    // Step 1: Open the door to our lair - create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        error("Opening the door failed. Did you forget the blueprints?");
    }

    // Step 2: Set up the lair's address - bind the socket to an IP and port
    portno = 8080;  // Our lair's secret port - only those with the key can enter!
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;  // Accept connections from any IP address
    serv_addr.sin_port = htons(portno);
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        error("Binding the lair to its address failed. Check if the port is occupied.");
    }

    // Step 3: Prepare for visitors - listen for incoming connections
    listen(sockfd, 5);  // Set up a waiting room for a maximum of 5 spies

    // Step 4: Welcome the spies - accept incoming connections
    clilen = sizeof(cli_addr);
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            error("Accepting a spy failed. Did you forget the secret handshake?");
        }

        // Step 5: Exchange secret messages - read and write to the spy
        char buffer[256];
        bzero(buffer, 256);
        int n = read(newsockfd, buffer, 255);
        if (n < 0) {
            error("Reading the secret message failed. Was the spy using invisible ink?");
        }

        printf("Secret message received: %s\n", buffer);
        
        // Prepare a response - our secret message to the spy
        char response[] = "Your mission, should you choose to accept it, is to decode this secret message.";
        n = write(newsockfd, response, strlen(response));
        if (n < 0) {
            error("Sending the response failed. Did our carrier pigeon get lost?");
        }

        // Mission accomplished - close the connection with the spy
        close(newsockfd);
    }

    // Step 6: Mission complete - close the lair
    close(sockfd);

    return 0;
}