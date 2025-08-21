//GEMINI-pro DATASET v1.0 Category: Chat server ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd, valread;
    struct sockaddr_in servaddr, cliaddr;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    printf("Hello! Welcome to the chat server. I'm all ears. Let's have some fun!\n");

    while (1) {
        int sin_size = sizeof(struct sockaddr_in);
        newsockfd = accept(sockfd, (struct sockaddr *)&cliaddr, &sin_size);
        if (newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        char buffer[256] = {0};
        valread = read(newsockfd, buffer, 256);
        if (valread < 0) {
            perror("read failed");
            exit(EXIT_FAILURE);
        }

        printf("Client says: %s\n", buffer);
        char *response = "Hey there! Thanks for the chat. Have a great day!\n";
        send(newsockfd, response, strlen(response), 0);

        close(newsockfd);
    }

    close(sockfd);
    return 0;
}