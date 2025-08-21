//Gemma-7B DATASET v1.0 Category: Simple Web Server ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_Clients 10

int main() {
    int sockfd, newsockfd, clientfd[MAX_Clients], i, j, n, port;
    char buffer[1024], client_name[256];
    struct sockaddr_in serv_addr, client_addr;

    // Shockingly fast server setup
    printf("Prepare for a shock, my friend...\n");
    printf("Creating a socket...\n");
    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    if (sockfd < 0) {
        perror("Socket creation error");
        exit(1);
    }

    // Binding the socket to a port... shockingly simple!
    serv_addr.sin_port = htons(8080);
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("Binding error");
        exit(1);
    }

    // Listening for clients... brace yourself!
    printf("The server is ready... prepare for an influx of clients...\n");
    listen(sockfd, MAX_Clients);

    // Handling clients... get ready for a shock!
    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&client_addr, NULL);
        if (newsockfd < 0) {
            perror("Accept error");
            continue;
        }

        // Getting the client name... shockingly straightforward!
        getpeername(newsockfd, client_name, sizeof(client_name));

        // Sending a welcome message... prepare for the client's shock!
        printf("Client %s connected! Prepare for a shock...\n", client_name);
        write(newsockfd, "WELCOME TO THE SHOCKINGLY FAST SERVER!", 50);

        // Closing the connection... with a sprinkle of shock!
        close(newsockfd);
    }

    return 0;
}