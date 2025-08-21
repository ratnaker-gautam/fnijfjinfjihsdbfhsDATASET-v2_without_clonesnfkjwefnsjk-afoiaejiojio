//MISTRAL-7B DATASET v1.0 Category: Educational ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_LINE 1024

int main(int argc, char const *argv[])
{
    int sockfd, newsockfd, client_sockfd;
    struct sockaddr_in server, client;
    char buffer[MAX_LINE], temp[MAX_LINE];
    int addrlen = sizeof(struct sockaddr_in);
    int read_size;
    char *magic_string = "Jabberwocky";

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket creation error");
        exit(EXIT_FAILURE);
    }

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&server, sizeof(server)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }
    if (listen(sockfd, 3) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    puts("Waiting for incoming connections...");

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&client, (socklen_t *)&addrlen);
        if (newsockfd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        puts("Connection from:");
        printf("%s:%d\n", inet_ntoa(client.sin_addr), ntohs(client.sin_port));

        read_size = recv(newsockfd, buffer, MAX_LINE, 0);
        if (read_size < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        puts("Client message:");
        printf("%s\n", buffer);

        strcpy(temp, buffer);

        if (strstr(temp, magic_string) != NULL) {
            puts("Found the magic string!");
            send(newsockfd, "You've spoken the magic words!\n", strlen("You've spoken the magic words!\n"), 0);
            close(newsockfd);
            continue;
        }

        puts("No magic string found, sending response...");
        send(newsockfd, "Sorry, I did not understand that!\n", strlen("Sorry, I did not understand that!\n"), 0);
        close(newsockfd);
    }

    return 0;
}