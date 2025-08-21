//Falcon2-11B DATASET v1.0 Category: Interprocess communication ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 1234

int main(int argc, char *argv[]) {
    int sockfd, portno, newsockfd, clilen, pid, status;
    struct sockaddr_in serv_addr, cli_addr;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Prepare server address struct
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    // Bind socket to server address
    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    listen(sockfd, 5);

    while (1) {
        // Accept a connection
        if ((newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, &clilen)) < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // Fork a child process to handle the connection
        pid = fork();
        if (pid < 0) {
            perror("fork failed");
            exit(EXIT_FAILURE);
        }

        // Child process
        if (pid == 0) {
            // Close the listen socket
            close(sockfd);

            // Handle the connection
            int recv_len;
            char recv_buf[1024];

            // Receive message from client
            recv_len = recv(newsockfd, recv_buf, sizeof(recv_buf), 0);
            if (recv_len < 0) {
                perror("recv failed");
                exit(EXIT_FAILURE);
            }

            // Send message back to client
            send(newsockfd, recv_buf, recv_len, 0);

            // Close the socket
            close(newsockfd);

            // Exit child process
            exit(EXIT_SUCCESS);
        }

        // Parent process
        else {
            // Wait for child process to finish
            wait(&status);

            // Close the socket
            close(newsockfd);

            // Exit parent process
            exit(EXIT_SUCCESS);
        }
    }

    return 0;
}