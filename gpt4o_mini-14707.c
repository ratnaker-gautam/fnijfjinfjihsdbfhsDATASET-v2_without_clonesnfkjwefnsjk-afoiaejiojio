//GPT-4o-mini DATASET v1.0 Category: Simple HTTP Proxy ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define BUF_SIZE 8192
#define PORT 8080

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int sockfd, newsockfd, portno = PORT;
    char buffer[BUF_SIZE];
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) error("ERROR opening socket");

    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
        error("ERROR on binding");

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (newsockfd < 0) error("ERROR on accept");

        memset(buffer, 0, BUF_SIZE);
        read(newsockfd, buffer, BUF_SIZE - 1);
        
        char *http_host = strstr(buffer, "Host: ");
        if (http_host) {
            http_host += 6;  // Move to start of Host
            char *end_host = strstr(http_host, "\r\n");
            if (end_host) *end_host = '\0';

            int remote_fd = socket(AF_INET, SOCK_STREAM, 0);
            if (remote_fd < 0) error("ERROR opening remote socket");

            struct sockaddr_in remote_addr;
            memset((char *) &remote_addr, 0, sizeof(remote_addr));
            remote_addr.sin_family = AF_INET;
            remote_addr.sin_port = htons(80); // HTTP default port
            
            inet_pton(AF_INET, http_host, &remote_addr.sin_addr);
            if (connect(remote_fd, (struct sockaddr *) &remote_addr, sizeof(remote_addr)) < 0)
                error("ERROR connecting to remote host");

            write(remote_fd, buffer, strlen(buffer));
            while (1) {
                memset(buffer, 0, BUF_SIZE);
                ssize_t n = read(remote_fd, buffer, BUF_SIZE - 1);
                if (n <= 0) break;
                write(newsockfd, buffer, n);
            }
            close(remote_fd);
        }
        close(newsockfd);
    }
    close(sockfd);
    return 0;
}