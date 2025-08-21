//Falcon2-11B DATASET v1.0 Category: Database querying ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <ctype.h>
#include <errno.h>

#define PORT 8080
#define BUF_SIZE 256

int main(int argc, char *argv[]) {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;
    char buffer[BUF_SIZE];
    char query[BUF_SIZE];

    if (argc!= 2) {
        printf("Usage: %s <query>\n", argv[0]);
        return 1;
    }

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    portno = PORT;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(portno);
    serv_addr.sin_addr.s_addr = INADDR_ANY;

    if (connect(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
        perror("ERROR connecting");
        exit(1);
    }

    printf("Enter your query: ");
    fgets(query, BUF_SIZE, stdin);
    query[strcspn(query, "\n")] = '\0';

    printf("Sending query...\n");
    n = send(sockfd, query, strlen(query), 0);
    if (n == -1) {
        perror("ERROR sending query");
        exit(1);
    }

    printf("Receiving response...\n");
    n = recv(sockfd, buffer, BUF_SIZE, 0);
    if (n == -1) {
        perror("ERROR receiving response");
        exit(1);
    }

    printf("Response: %s\n", buffer);

    close(sockfd);
    return 0;
}