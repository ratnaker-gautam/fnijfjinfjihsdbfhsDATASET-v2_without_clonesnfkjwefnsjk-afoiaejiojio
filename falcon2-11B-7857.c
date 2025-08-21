//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <time.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <ctype.h>
#include <signal.h>
#include <pthread.h>

#define BUF_SIZE 4096
#define MAX_CLIENTS 5
#define PORT 12345
#define MAX_LOG_LEN 1024

int main() {
    int sockfd, newsockfd, pid, n;
    struct sockaddr_in serveraddr, clientaddr;
    int addrlen = sizeof(clientaddr);
    char buffer[BUF_SIZE];
    char log[MAX_LOG_LEN];
    char *p;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // Set up server address struct
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    serveraddr.sin_port = htons(PORT);

    // Bind socket to local address
    if (bind(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Listen for incoming connections
    listen(sockfd, MAX_CLIENTS);

    while (1) {
        // Accept a connection
        if ((newsockfd = accept(sockfd, (struct sockaddr *)&clientaddr, &addrlen)) < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        // Create a new process for each connection
        if (fork() == 0) {
            // Close the socket in the child process
            close(sockfd);

            // Set up a new socket
            if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
                perror("ERROR opening socket");
                exit(1);
            }

            // Set up server address struct
            serveraddr.sin_family = AF_INET;
            serveraddr.sin_addr.s_addr = INADDR_ANY;
            serveraddr.sin_port = htons(PORT);

            // Connect to the new client
            if (connect(sockfd, (struct sockaddr *)&clientaddr, sizeof(clientaddr)) < 0) {
                perror("ERROR on connecting");
                exit(1);
            }

            // Read from the new client
            while ((n = read(sockfd, buffer, BUF_SIZE)) > 0) {
                buffer[n] = '\0';

                // Write to the original client
                if (write(newsockfd, buffer, n) < 0) {
                    perror("ERROR writing to socket");
                    exit(1);
                }

                // Check for EOF
                if (buffer[0] == '\0') {
                    break;
                }
            }

            // Close the socket
            close(sockfd);
            close(newsockfd);

            // Exit the child process
            exit(0);
        }

        // Close the socket in the parent process
        close(newsockfd);
    }

    // Clean up and exit
    close(sockfd);
    return 0;
}