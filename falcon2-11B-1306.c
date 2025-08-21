//Falcon2-11B DATASET v1.0 Category: Building a POP3 Client ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

int main(int argc, char *argv[]) {
    struct sockaddr_in server;
    int sockfd, portno, n;
    char buffer[1024];

    // create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    // store server address and port number
    server.sin_family = AF_INET;
    server.sin_port = htons(110);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // connect to the server
    if (connect(sockfd, (struct sockaddr *) &server, sizeof(server)) < 0) {
        perror("ERROR connecting");
        exit(1);
    }

    // send POP3 command
    printf("POP3 client\n");
    strcpy(buffer, "USER\r\n");
    write(sockfd, buffer, strlen(buffer));
    fflush(stdout);

    // receive server response
    bzero(buffer, sizeof(buffer));
    n = read(sockfd, buffer, sizeof(buffer) - 1);
    buffer[n] = '\0';
    printf("Server response: %s\n", buffer);

    // send POP3 command
    strcpy(buffer, "PASS\r\n");
    write(sockfd, buffer, strlen(buffer));
    fflush(stdout);

    // receive server response
    bzero(buffer, sizeof(buffer));
    n = read(sockfd, buffer, sizeof(buffer) - 1);
    buffer[n] = '\0';
    printf("Server response: %s\n", buffer);

    // send POP3 command
    strcpy(buffer, "LIST\r\n");
    write(sockfd, buffer, strlen(buffer));
    fflush(stdout);

    // receive server response
    bzero(buffer, sizeof(buffer));
    n = read(sockfd, buffer, sizeof(buffer) - 1);
    buffer[n] = '\0';
    printf("Server response: %s\n", buffer);

    // close the socket
    close(sockfd);

    return 0;
}