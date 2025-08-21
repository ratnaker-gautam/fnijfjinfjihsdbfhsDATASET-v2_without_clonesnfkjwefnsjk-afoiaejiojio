//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

// Maximum size of HTTP request
#define MAX_REQUEST_SIZE 8192

// Default port for HTTP Proxy
#define HTTP_PROXY_PORT 8080

void handleRequest(int sockfd, char* buf, int len) {
    int bytesRead = recv(sockfd, buf, len, 0);
    if (bytesRead == -1) {
        printf("Error while receiving data from client\n");
        return;
    }
    printf("Received HTTP request: %s\n", buf);
    // Do something with the received data
    // For example, send it to the destination server
}

int main() {
    int sockfd, portno;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = HTTP_PROXY_PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);
    printf("HTTP Proxy server is listening on port %d\n", portno);

    while (1) {
        int newsockfd, portno;
        struct sockaddr_in cli_addr;
        socklen_t clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }
        printf("Connected by client: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        char buf[MAX_REQUEST_SIZE];
        int len = read(newsockfd, buf, MAX_REQUEST_SIZE);
        if (len < 0) {
            perror("ERROR reading from client");
            exit(1);
        }
        handleRequest(newsockfd, buf, len);

        printf("Closing connection with client\n");
        close(newsockfd);
    }

    close(sockfd);
    return 0;
}