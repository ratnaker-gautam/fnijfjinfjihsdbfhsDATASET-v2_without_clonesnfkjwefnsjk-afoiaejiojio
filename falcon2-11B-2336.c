//Falcon2-11B DATASET v1.0 Category: Browser Plugin ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/wait.h>
#include <netdb.h>

int main() {
    int sockfd, portno, newsockfd, n;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    char buffer[1024] = {0};

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Set socket option for reusing socket
    if (setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("ERROR on setsockopt");
        exit(1);
    }

    // Initialize server address structure
    memset((char *)&serv_addr, '\0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    // Bind the socket to the address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    printf("Listening on port 8080\n");

    // Accept incoming connections
    newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &n);
    if (newsockfd < 0) {
        perror("ERROR on accept");
        exit(1);
    }

    // Receive data from client
    while ((n = recv(newsockfd, buffer, 1024, 0)) > 0) {
        printf("Received %d bytes from client: %s\n", n, buffer);

        // Send response back to client
        send(newsockfd, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello World!</h1></body></html>\r\n", strlen("HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n<html><body><h1>Hello World!</h1></body></html>\r\n"), 0);

        // Close the connection
        close(newsockfd);
    }

    return 0;
}