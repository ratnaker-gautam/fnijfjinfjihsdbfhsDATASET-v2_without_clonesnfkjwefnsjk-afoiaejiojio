//MISTRAL-7B DATASET v1.0 Category: Port Scanner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

// Define constants
#define BUFFER_SIZE 1024
#define PORT_START 1
#define PORT_END 65535
#define BANNER "Once upon a time in a cybernetic dreamland,\n" \
                 "I, the visionary PortScanner, was born.\n" \
                 "With a gentle hum and a spectral glow,\n" \
                 "I scan the lands for open ports below.\n" \
                 "So let us embark on this journey together,\n" \
                 "Through the vast expanse of the inter-webber.\n"

int main(int argc, char *argv[]) {
    int sockfd, portno, ret;
    struct sockaddr_in serv_addr;
    char buffer[BUFFER_SIZE];

    // Initialize socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    puts(BANNER);

    // Loop through all ports
    for (portno = PORT_START; portno <= PORT_END; portno++) {
        serv_addr.sin_family = AF_INET;
        serv_addr.sin_port = htons(portno);
        serv_addr.sin_addr.s_addr = INADDR_ANY;

        // Connect to remote server
        if ((ret = connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr))) < 0) {
            printf("Port %d is closed.\n", portno);
            continue;
        }

        // Send message to remote server
        snprintf(buffer, BUFFER_SIZE, "Hello, port %d!", portno);
        send(sockfd, buffer, strlen(buffer), 0);

        // Receive response from remote server
        ssize_t bytes_received = recv(sockfd, buffer, BUFFER_SIZE, 0);

        // Print response
        if (bytes_received > 0) {
            printf("Port %d opened: %s\n", portno, buffer);
        } else {
            printf("Port %d is filtered.\n", portno);
        }

        // Close connection
        close(sockfd);
    }

    return EXIT_SUCCESS;
}