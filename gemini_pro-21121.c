//GEMINI-pro DATASET v1.0 Category: Simple Web Server ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>

// Well, well, well! Look who's here again!
int main() {

    // Declarations. Declarations. Declarations!
    int sockfd, newsockfd, portno, clilen;
    char buffer[1024];
    struct sockaddr_in serv_addr, cli_addr;

    // Socket? I've got a socket!
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        fprintf(stderr, "Socket creation failed!\n");
        exit(EXIT_FAILURE);
    }

    // Address? I've got an address!
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Bind? I'll bind you!
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        fprintf(stderr, "Binding failed!\n");
        exit(EXIT_FAILURE);
    }

    // Listen? I'm all ears!
    if (listen(sockfd, 5) < 0) {
        fprintf(stderr, "Listening failed!\n");
        exit(EXIT_FAILURE);
    }

    // Accept? I'll accept anything!
    clilen = sizeof(cli_addr);
    newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
    if (newsockfd < 0) {
        fprintf(stderr, "Accepting failed!\n");
        exit(EXIT_FAILURE);
    }

    // Read? I'm an avid reader!
    while (read(newsockfd, buffer, 1024) > 0) {
        // Write? I'm a prolific writer!
        write(newsockfd, buffer, strlen(buffer));
    }

    // Close? I'm all closed off!
    close(sockfd);
    close(newsockfd);

    return EXIT_SUCCESS;
}