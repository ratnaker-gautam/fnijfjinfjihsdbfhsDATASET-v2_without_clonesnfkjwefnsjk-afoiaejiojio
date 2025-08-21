//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: calm
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char* argv[]) {
    int sockfd, portno, newsockfd, valread;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];

    // Server socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket creation failed");
        exit(1);
    }

    // Server address structure
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8000);

    // Server socket bind
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    // Server socket listen
    if (listen(sockfd, 3) < 0) {
        perror("listen");
        exit(1);
    }

    printf("Waiting for connections\n");

    while (1) {
        // Accept connections
        if ((newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&valread)) < 0) {
            perror("accept");
            exit(1);
        }

        printf("Client (%s, %d) connected\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Read from client
        if (read(newsockfd, buffer, sizeof(buffer)) < 0) {
            perror("read");
            exit(1);
        }

        // Send back "Hello World!"
        if (write(newsockfd, "Hello World!", sizeof("Hello World!") - 1) < 0) {
            perror("write");
            exit(1);
        }

        // Close connection
        close(newsockfd);
    }

    return 0;
}