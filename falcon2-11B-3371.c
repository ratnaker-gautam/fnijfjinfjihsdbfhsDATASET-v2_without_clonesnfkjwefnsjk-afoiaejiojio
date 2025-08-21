//Falcon2-11B DATASET v1.0 Category: Checkers Game ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>
#include <arpa/inet.h>
#include <time.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    struct hostent *server;

    // Create a socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    // Bind socket to a port
    portno = 8080;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr*)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind() error");
        exit(1);
    }

    // Listen for connections
    if (listen(sockfd, 5) < 0) {
        perror("listen() error");
        exit(1);
    }

    printf("Waiting for connections...\n");

    // Accept a connection
    sockfd = accept(sockfd, (struct sockaddr*)NULL, NULL);

    if (sockfd < 0) {
        perror("accept() error");
        exit(1);
    }

    printf("Connection accepted.\n");

    // Create a thread for each connection
    if (fork() == 0) {
        close(sockfd);

        // In child process, create a new thread
        int thread_id = fork();

        if (thread_id < 0) {
            perror("fork() error");
            exit(1);
        }

        if (thread_id == 0) {
            printf("New thread created with ID: %d\n", getpid());

            // Wait for the parent thread to finish
            while (1) {
                sleep(1);
            }
        }
    }

    return 0;
}