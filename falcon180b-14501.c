//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>
#include <errno.h>

#define MAX 100
#define PORT 1234
#define SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clilen, sd;
    char buffer[SIZE];
    struct sockaddr_in serv_addr, cli_addr;
    int num;
    pid_t pid;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if(bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, 5);

    while(1) {
        clilen = sizeof(cli_addr);
        newsockfd = accept(sockfd, (struct sockaddr*)&cli_addr, &clilen);
        if(newsockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        printf("New connection\n");

        pid = fork();
        if(pid == 0) {
            close(sockfd);

            while(1) {
                num = read(newsockfd, buffer, SIZE);
                if(num <= 0) {
                    printf("Client disconnected\n");
                    exit(EXIT_SUCCESS);
                }

                printf("Received message : %s\n", buffer);

                if(strcmp(buffer, "exit") == 0) {
                    printf("Closing connection\n");
                    exit(EXIT_SUCCESS);
                }

                sprintf(buffer, "Current temperature is %d degrees Celsius", rand()%MAX+1);
                write(newsockfd, buffer, strlen(buffer));
            }
        }
        else {
            close(newsockfd);
        }
    }

    return 0;
}