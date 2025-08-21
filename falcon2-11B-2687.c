//Falcon2-11B DATASET v1.0 Category: Networking ; Style: all-encompassing
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_BUFFER_SIZE 1024
#define PORT 8080
#define MAX_CONNECTIONS 5

int main() {
    struct sockaddr_in server;
    int sockfd, connfd;
    char buffer[MAX_BUFFER_SIZE];
    int n;
    pid_t child_pid;

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(PORT);

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error creating socket");
        exit(EXIT_FAILURE);
    }

    if (bind(sockfd, (struct sockaddr*)&server, sizeof(server)) < 0) {
        perror("Error binding");
        exit(EXIT_FAILURE);
    }

    listen(sockfd, MAX_CONNECTIONS);

    while (1) {
        connfd = accept(sockfd, NULL, NULL);
        if (connfd < 0) {
            perror("Error accepting connection");
            exit(EXIT_FAILURE);
        }

        printf("Connection accepted\n");

        child_pid = fork();
        if (child_pid < 0) {
            perror("Error forking");
            exit(EXIT_FAILURE);
        }
        else if (child_pid == 0) {
            // Child process
            close(sockfd);
            close(connfd);

            printf("Child process: %d\n", getpid());
            execv("/bin/bash", NULL);
        }
        else {
            // Parent process
            close(connfd);

            while (1) {
                n = read(connfd, buffer, sizeof(buffer));
                if (n < 0) {
                    perror("Error reading from child");
                    exit(EXIT_FAILURE);
                }
                else if (n == 0) {
                    printf("Connection closed by child\n");
                    exit(EXIT_SUCCESS);
                }
                else {
                    printf("Message from child: %s\n", buffer);
                }
            }
        }
    }

    return 0;
}