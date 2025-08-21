//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(void)
{
    int sockfd, portno;
    struct sockaddr_in serveraddr;
    char buffer[256];

    /* Create socket file descriptor */
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    /* Initialize server address structure */
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_addr.s_addr = INADDR_ANY;
    serveraddr.sin_port = htons(PORT);

    /* Bind to the port */
    if (bind(sockfd, (struct sockaddr *)&serveraddr, sizeof(serveraddr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    printf("Web server started on port %d\n", PORT);

    /* Now keep talking with the clients */
    for (;;) {
        int clientfd = accept(sockfd, NULL, NULL);
        if (clientfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        while (1) {
            int n = read(clientfd, buffer, 256);
            if (n < 0) {
                perror("read failed");
                close(clientfd);
                break;
            }
            else if (n == 0) {
                break;
            }
            else {
                printf("Received %d bytes: %s\n", n, buffer);
            }
        }

        close(clientfd);
    }

    close(sockfd);
    return 0;
}