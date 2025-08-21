//Falcon2-11B DATASET v1.0 Category: Building a FTP Client ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

#define PORT 21
#define MAX_BUFFER_SIZE 1024

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[MAX_BUFFER_SIZE];
    char command[50];

    if ( (sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0 ) {
        printf("socket failed\n");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        printf("bind failed\n");
        exit(1);
    }

    listen(sockfd, 5);
    printf("Listening on port %d\n", PORT);

    while (1) {
        sockfd = accept(sockfd, (struct sockaddr *) &serv_addr, (socklen_t *) &portno);
        printf("Accepted connection from client\n");

        while ((n = read(sockfd, buffer, MAX_BUFFER_SIZE)) > 0) {
            printf("Received: %s\n", buffer);

            if (strstr(buffer, "QUIT")!= NULL) {
                printf("Client wants to quit, terminating connection...\n");
                close(sockfd);
                break;
            }

            if (strstr(buffer, "LIST")!= NULL) {
                printf("Sending directory listing...\n");
                snprintf(command, sizeof(command), "ls -l %s", "/");
                system(command);
            } else if (strstr(buffer, "GET")!= NULL) {
                printf("Sending file...\n");
                snprintf(command, sizeof(command), "cat %s | nc -l -p %d", "/etc/passwd", PORT);
                system(command);
            } else if (strstr(buffer, "PUT")!= NULL) {
                printf("Receiving file...\n");
                read(sockfd, buffer, MAX_BUFFER_SIZE);
            }
        }

        close(sockfd);
        printf("Connection terminated\n");
    }

    return 0;
}