//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

#define PORT 80
#define MAX_CONNECTION 10

int main(int argc, char *argv[]) {
    int sockfd, new_sockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    int n;
    pid_t pid;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error in creating socket");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Error in binding");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, MAX_CONNECTION);

    while (1) {
        clilen = sizeof(cli_addr);
        new_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (new_sockfd < 0) {
            perror("Error in accept");
            exit(EXIT_FAILURE);
        }

        pid = fork();
        if (pid < 0) {
            perror("Error in fork");
            exit(EXIT_FAILURE);
        }
        else if (pid == 0) {
            close(sockfd);
            close(new_sockfd);
            int optval = 1;
            if (setsockopt(new_sockfd, SOL_SOCKET, SO_REUSEADDR, &optval, sizeof(optval)) < 0) {
                perror("Error in setting option");
                exit(EXIT_FAILURE);
            }

            if (connect(new_sockfd, (struct sockaddr *) &cli_addr, sizeof(cli_addr)) < 0) {
                perror("Error in connecting");
                exit(EXIT_FAILURE);
            }

            printf("Client connected from %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));
            while (1) {
                n = read(new_sockfd, buffer, sizeof(buffer));
                if (n <= 0) {
                    printf("Client disconnected\n");
                    break;
                }
                else {
                    write(new_sockfd, buffer, n);
                }
            }

            close(new_sockfd);
            exit(EXIT_SUCCESS);
        }
    }

    close(sockfd);
    return 0;
}