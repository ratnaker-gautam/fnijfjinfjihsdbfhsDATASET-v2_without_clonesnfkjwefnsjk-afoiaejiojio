//Falcon2-11B DATASET v1.0 Category: Chat server ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main() {
    int sockfd, portno, newsockfd, pid, c;
    struct sockaddr_in serv_addr, cli_addr;
    char buf[256];
    char client_name[20];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(8080);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &portno);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        pid = fork();
        if (pid < 0) {
            perror("ERROR on fork");
            exit(1);
        } else if (pid == 0) {
            /* child process */
            close(sockfd);
            while ((c = recv(newsockfd, buf, sizeof(buf), 0)) > 0) {
                printf("Received: %s\n", buf);
                printf("Enter your name: ");
                fgets(client_name, sizeof(client_name), stdin);
                strcpy(buf, client_name);
                send(newsockfd, buf, strlen(buf), 0);
            }
            close(newsockfd);
            exit(0);
        } else {
            /* parent process */
            close(newsockfd);
        }
    }

    return 0;
}