//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <time.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <signal.h>

#define PORT 8080

int main() {
    int sockfd, newsockfd;
    struct sockaddr_in serv_addr, cli_addr;
    int n;
    char buffer[1024];
    char command[1024];
    char reply[1024];

    signal(SIGPIPE, SIG_IGN);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    listen(sockfd, 5);

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &n);
        if (newsockfd < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connected to: %s:%d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        while (1) {
            n = read(newsockfd, buffer, sizeof(buffer));
            if (n <= 0) {
                perror("ERROR reading from socket");
                exit(1);
            }

            printf("Received: %s\n", buffer);

            strcpy(command, buffer);
            strtok(command, " ");
            if (strcmp(command, "LED ON") == 0) {
                printf("LED ON\n");
                // TODO: Implement LED ON command
                sleep(1);
                printf("LED OFF\n");
                // TODO: Implement LED OFF command
                sleep(1);
            } else if (strcmp(command, "MOTION DETECT") == 0) {
                printf("MOTION DETECT\n");
                // TODO: Implement MOTION DETECT command
                sleep(1);
            } else if (strcmp(command, "TEMPERATURE") == 0) {
                printf("TEMPERATURE\n");
                // TODO: Implement TEMPERATURE command
                sleep(1);
            } else if (strcmp(command, "HUMIDITY") == 0) {
                printf("HUMIDITY\n");
                // TODO: Implement HUMIDITY command
                sleep(1);
            } else if (strcmp(command, "AIR QUALITY") == 0) {
                printf("AIR QUALITY\n");
                // TODO: Implement AIR QUALITY command
                sleep(1);
            } else {
                printf("Unknown command: %s\n", buffer);
            }

            memset(buffer, 0, sizeof(buffer));
            memset(reply, 0, sizeof(reply));

            snprintf(reply, sizeof(reply), "OK\n");
            n = write(newsockfd, reply, strlen(reply));
            if (n < 0) {
                perror("ERROR writing to socket");
                exit(1);
            }
        }
    }

    close(newsockfd);
    close(sockfd);
    return 0;
}