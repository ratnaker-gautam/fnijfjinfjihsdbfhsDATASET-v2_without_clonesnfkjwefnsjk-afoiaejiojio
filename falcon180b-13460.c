//Falcon-180B DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define TRUE  1
#define FALSE 0
#define BUF_SIZE 1024
#define PORT 8080

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUF_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        printf("Error : Could not create socket\n");
        exit(0);
    }

    bzero(buffer, BUF_SIZE);

    sprintf(buffer, "Welcome to Remote Control Vehicle Simulation!\n");
    send(sockfd, buffer, strlen(buffer), 0);

    while (1) {
        bzero(buffer, BUF_SIZE);
        recv(sockfd, buffer, BUF_SIZE, 0);

        if (strcmp(buffer, "forward") == 0) {
            sprintf(buffer, "Vehicle is moving forward...\n");
        } else if (strcmp(buffer, "backward") == 0) {
            sprintf(buffer, "Vehicle is moving backward...\n");
        } else if (strcmp(buffer, "left") == 0) {
            sprintf(buffer, "Vehicle is turning left...\n");
        } else if (strcmp(buffer, "right") == 0) {
            sprintf(buffer, "Vehicle is turning right...\n");
        } else if (strcmp(buffer, "stop") == 0) {
            sprintf(buffer, "Vehicle has stopped...\n");
        } else {
            sprintf(buffer, "Invalid command!\n");
        }

        send(sockfd, buffer, strlen(buffer), 0);
    }

    close(sockfd);
    return 0;
}