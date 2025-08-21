//MISTRAL-7B DATASET v1.0 Category: Socket programming ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int create_socket(int port) {
    int sockfd;
    struct sockaddr_in serv_addr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0)
        die("ERROR opening socket");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(port);
    serv_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0)
        die("ERROR on binding");

    if (listen(sockfd, 5) < 0)
        die("ERROR on listening");

    return sockfd;
}

int main() {
    int sockfd, newsockfd, client_sockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[BUFFER_SIZE];
    int port = PORT;

    sockfd = create_socket(port);

    printf("Waiting for incoming connections...\n");

    while (1) {
        clilen = sizeof(cli_addr);
        client_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (client_sockfd < 0)
            die("ERROR on accept");

        printf("New connection from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        read(client_sockfd, buffer, BUFFER_SIZE);
        printf("Client message: %s\n", buffer);

        send(client_sockfd, "Hello from server", strlen("Hello from server"), 0);

        close(client_sockfd);
    }

    close(sockfd);

    return 0;
}