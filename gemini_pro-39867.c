//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    // What is a socket, exactly?
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        exit(1);
    }

    // Where is this socket going to live?
    struct sockaddr_in serv_addr;
    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(9000);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    // How do we connect to the socket?
    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        exit(1);
    }

    // What message do we want to send?
    char buffer[256];
    strcpy(buffer, "Hello from client!");

    // How do we write to the socket?
    int n = write(sockfd, buffer, strlen(buffer));
    if (n < 0) {
        perror("write");
        exit(1);
    }

    // Did we get a response?
    memset(buffer, 0, sizeof(buffer));
    n = read(sockfd, buffer, sizeof(buffer));
    if (n < 0) {
        perror("read");
        exit(1);
    }

    // What did the server say?
    printf("Server: %s\n", buffer);

    // How do we close the connection?
    close(sockfd);

    return 0;
}