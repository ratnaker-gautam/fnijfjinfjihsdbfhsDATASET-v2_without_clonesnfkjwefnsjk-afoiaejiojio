//GEMINI-pro DATASET v1.0 Category: File Synchronizer ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BUFSIZE 1024
#define PORT 5555

int main() {
    int sockfd, newsockfd, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFSIZE];
    char filename[BUFSIZE];

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Set up the server address
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind the socket to the server address
    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for connections
    listen(sockfd, 5);

    // Accept connections
    while (1) {
        socklen_t clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        // Read the filename from the client
        memset(filename, 0, sizeof(filename));
        n = read(newsockfd, filename, BUFSIZE);
        if (n < 0) {
            perror("ERROR reading filename");
            exit(1);
        }

        // Open the file
        int fd = open(filename, O_RDONLY);
        if (fd < 0) {
            perror("ERROR opening file");
            exit(1);
        }

        // Send the file to the client
        while ((n = read(fd, buffer, BUFSIZE)) > 0) {
            if (write(newsockfd, buffer, n) < 0) {
                perror("ERROR writing to socket");
                exit(1);
            }
        }

        // Close the file
        close(fd);

        // Close the connection
        close(newsockfd);
    }

    // Close the socket
    close(sockfd);

    return 0;
}