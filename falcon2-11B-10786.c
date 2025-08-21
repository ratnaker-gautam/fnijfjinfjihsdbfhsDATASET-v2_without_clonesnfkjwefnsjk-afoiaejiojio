//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <string.h>

#define MAX_CONNECTION 1024

void* getHostByName(const char* host) {
    struct hostent* he;
    he = gethostbyname(host);
    if (he == NULL) {
        perror("gethostbyname() error");
        exit(EXIT_FAILURE);
    }
    return (void*) he->h_addr;
}

int main() {
    int sockfd, new_socket, portno, n;
    struct sockaddr_in server_addr, cli_addr;
    struct hostent* he;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    memset((char*) &server_addr, '0', sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    server_addr.sin_port = htons(80);

    if (connect(sockfd, (struct sockaddr*) &server_addr, sizeof(server_addr)) < 0) {
        perror("ERROR connecting");
        exit(EXIT_FAILURE);
    }

    printf("Connected to server!\n");

    while (1) {
        bzero((char*) &cli_addr, sizeof(cli_addr));
        cli_addr.sin_family = AF_INET;
        cli_addr.sin_addr.s_addr = inet_addr("0.0.0.0");
        cli_addr.sin_port = htons(0);

        new_socket = accept(sockfd, (struct sockaddr*) &cli_addr, (socklen_t*) &n);

        if (new_socket < 0) {
            perror("ERROR on accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while ((n = read(new_socket, buffer, sizeof(buffer))) > 0) {
            if (write(sockfd, buffer, n) == -1) {
                perror("ERROR writing to socket");
                exit(EXIT_FAILURE);
            }
        }

        if (n < 0) {
            perror("ERROR reading from socket");
            exit(EXIT_FAILURE);
        }

        close(new_socket);
    }

    return 0;
}