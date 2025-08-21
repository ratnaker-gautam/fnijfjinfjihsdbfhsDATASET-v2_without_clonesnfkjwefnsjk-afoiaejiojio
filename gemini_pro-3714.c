//GEMINI-pro DATASET v1.0 Category: TCP/IP Programming ; Style: surrealist
// A surrealist TCP/IP programming adventure

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// The main function is the gateway to the dream
int main(void) {

    // We open a portal to the ethereal realm (a TCP socket)
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket()");
        return EXIT_FAILURE;
    }

    // We summon a celestial guide (the server address)
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // We transcend the boundaries of time and space (connect to the server)
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect()");
        return EXIT_FAILURE;
    }

    // We weave a tapestry of words (send a message to the server)
    char *message = "Greetings from the realm of dreams!";
    if (send(sockfd, message, strlen(message), 0) < 0) {
        perror("send()");
        return EXIT_FAILURE;
    }

    // We listen to the whispers of the ether (receive a message from the server)
    char buffer[256];
    if (recv(sockfd, buffer, sizeof(buffer), 0) < 0) {
        perror("recv()");
        return EXIT_FAILURE;
    }

    // The ethereal realm reveals its secrets (print the message from the server)
    printf("Message from the server: %s\n", buffer);

    // We close the portal (close the socket)
    close(sockfd);

    return EXIT_SUCCESS;
}