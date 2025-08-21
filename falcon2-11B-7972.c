//Falcon2-11B DATASET v1.0 Category: Firewall ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <string.h>

int main() {
    int sockfd, portno, newsockfd, clilen;
    struct sockaddr_in serveraddr, clientaddr;

    char buffer[256];

    int i = 0;
    socklen_t size = sizeof(struct sockaddr_in);
    while (1) {
        portno = 1234 + i;
        sockfd = socket(AF_INET, SOCK_STREAM, 0);
        if (sockfd == -1) {
            printf("Error in socket creation\n");
            continue;
        }
        bzero((char *) &serveraddr, sizeof(serveraddr));
        serveraddr.sin_family = AF_INET;
        serveraddr.sin_addr.s_addr = INADDR_ANY;
        serveraddr.sin_port = htons(portno);
        if (bind(sockfd, (struct sockaddr *) &serveraddr, sizeof(serveraddr)) == -1) {
            printf("Error in binding socket\n");
            continue;
        }
        listen(sockfd, 5);
        clilen = sizeof(clientaddr);
        newsockfd = accept(sockfd, (struct sockaddr *) &clientaddr, &clilen);
        if (newsockfd == -1) {
            printf("Error in accepting connection\n");
            continue;
        }
        printf("Connection from %s:%d established\n",
                inet_ntoa(clientaddr.sin_addr),
                ntohs(clientaddr.sin_port));
        while (1) {
            bzero(buffer, 256);
            if (read(newsockfd, buffer, 255) == -1) {
                printf("Error in reading from client\n");
                break;
            }
            buffer[255] = '\0';
            printf("Received message: %s\n", buffer);
            if (strcmp(buffer, "quit") == 0) {
                printf("Closing connection with client\n");
                shutdown(newsockfd, SHUT_RDWR);
                close(newsockfd);
                break;
            }
            if (write(newsockfd, buffer, strlen(buffer)) == -1) {
                printf("Error in writing to client\n");
                break;
            }
        }
        printf("Connection closed with client\n");
        close(newsockfd);
        close(sockfd);
    }
    return 0;
}