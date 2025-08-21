//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <netdb.h>
#include <time.h>

int main() {
    int sockfd, valread, portno, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[256];
    char response[256];
    int flag;

    // Server configuration
    portno = 8080;
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    // Start listening for incoming connections
    listen(sockfd, 5);
    printf("Server listening on port %d\n", portno);

    while (1) {
        bzero((char *) &cli_addr, sizeof(cli_addr));
        socklen_t clilen = sizeof(cli_addr);
        valread = sizeof(cli_addr);

        if ((n = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen)) < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        printf("Connection from %s:%d established\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        // Get the command from the client
        bzero(buffer, 256);
        valread = read(n, buffer, 255);
        buffer[valread] = '\0';

        // Process the command
        if (strcmp(buffer, "lights_on") == 0) {
            printf("Lights are now on\n");
            write(n, response, strlen(response));
        } else if (strcmp(buffer, "lights_off") == 0) {
            printf("Lights are now off\n");
            write(n, response, strlen(response));
        } else if (strcmp(buffer, "fan_on") == 0) {
            printf("Fan is now on\n");
            write(n, response, strlen(response));
        } else if (strcmp(buffer, "fan_off") == 0) {
            printf("Fan is now off\n");
            write(n, response, strlen(response));
        } else if (strcmp(buffer, "door_open") == 0) {
            printf("Door is now open\n");
            write(n, response, strlen(response));
        } else if (strcmp(buffer, "door_close") == 0) {
            printf("Door is now closed\n");
            write(n, response, strlen(response));
        } else {
            write(n, response, strlen(response));
            printf("Invalid command\n");
        }

        // Clean up the connection
        close(n);
    }

    close(sockfd);
    return 0;
}