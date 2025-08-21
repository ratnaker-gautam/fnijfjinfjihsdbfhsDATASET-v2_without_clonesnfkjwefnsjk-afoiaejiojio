//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 8080

int main() {
    int sockfd, valread, valwrite, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    char msg[] = "Welcome to IDS";
    int opt = 1;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd == -1) {
        perror("socket creation failed");
        exit(EXIT_FAILURE);
    }

    memset((char *)&serv_addr, '0', sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&valread);

        if (newsockfd == -1) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("Connected with %s\n", inet_ntoa(cli_addr.sin_addr));

        while ((valread = recv(newsockfd, buffer, sizeof(buffer), 0)) > 0) {
            if (strcmp(buffer, msg) == 0) {
                printf("Detected IDS\n");
                close(newsockfd);
                exit(EXIT_SUCCESS);
            }
        }
    }

    return 0;
}