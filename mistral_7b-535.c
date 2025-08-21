//MISTRAL-7B DATASET v1.0 Category: Client Server Application ; Style: Linus Torvalds
#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(EXIT_FAILURE);
}

int main() {
    int sockfd, newsockfd, client_sockfd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[BUFFER_SIZE];
    int read_size;
    char *greetings[] = {"Hello, you've connected to the server!\n",
                          "Welcome to the world of client-server communication!\n",
                          "I'm glad you could join me here!\n"};

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        error("ERROR opening socket");
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        error("ERROR on binding");
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);

    printf("Listening for incoming connections...\n");

    while (1) {
        client_sockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen);

        if (client_sockfd < 0) {
            error("ERROR on accept");
        }

        printf("New connection from %s:%d\n",
               inet_ntoa(cli_addr.sin_addr),
               ntohs(cli_addr.sin_port));

        send(client_sockfd, greetings[rand() % 3], strlen(greetings[rand() % 3]), 0);

        while ((read_size = recv(client_sockfd, buffer, BUFFER_SIZE, 0)) > 0) {
            printf("Received message from client: %s\n", buffer);
        }

        close(client_sockfd);
    }

    close(sockfd);
    return 0;
}