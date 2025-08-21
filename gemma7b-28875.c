//Gemma-7B DATASET v1.0 Category: Internet Speed Test Application ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/socket.h>
#include <netdb.h>

#define SERVER_PORT 8888

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[1024];
    int n, i, j, k, l, m, o, p, q, r, s, t, u, v, w, x, y, z;

    // Socket setup
    sockfd = socket(AF_INET, SOCK_STREAM, htons(SERVER_PORT));
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(1);
    }

    // Binding the socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    if (bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        exit(1);
    }

    // Listening for clients
    newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
    if (newsockfd < 0) {
        perror("Error accepting client connection");
        exit(1);
    }

    // Sending a test file
    FILE *fp = fopen("test.txt", "r");
    if (fp == NULL) {
        perror("Error opening file");
        exit(1);
    }
    while ((n = fread(buffer, 1, 1024, fp)) > 0) {
        write(newsockfd, buffer, n);
    }
    fclose(fp);

    // Closing the socket
    close(newsockfd);
    close(sockfd);

    return 0;
}