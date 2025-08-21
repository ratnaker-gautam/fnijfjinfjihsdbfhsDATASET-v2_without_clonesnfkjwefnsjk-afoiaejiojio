//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>

#define PORT 8080

int main() {
    int sockfd, new_sockfd, valread, numbytes, n;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[1024];
    int opt = 1;

    // create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // bind socket
    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    // listen for incoming connections
    listen(sockfd, 5);

    while (1) {
        // accept a connection
        new_sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &numbytes);
        if (new_sockfd < 0) {
            perror("accept failed");
            exit(EXIT_FAILURE);
        }

        // receive data from client
        bzero(buffer, sizeof(buffer));
        valread = recv(new_sockfd, buffer, sizeof(buffer), 0);
        if (valread < 0) {
            perror("recv failed");
            exit(EXIT_FAILURE);
        }

        // process received data
        if (strcmp(buffer, "turn on light") == 0) {
            printf("Turning on light\n");
            // code to turn on light
        } else if (strcmp(buffer, "turn off light") == 0) {
            printf("Turning off light\n");
            // code to turn off light
        } else if (strcmp(buffer, "set temperature") == 0) {
            printf("Setting temperature\n");
            // code to set temperature
        } else if (strcmp(buffer, "get temperature") == 0) {
            printf("Temperature: %d\n", 25);
            // code to get temperature
        } else {
            printf("Unknown command\n");
        }

        // send data back to client
        bzero(buffer, sizeof(buffer));
        sprintf(buffer, "Command executed\n");
        n = send(new_sockfd, buffer, sizeof(buffer), 0);
        if (n < 0) {
            perror("send failed");
            exit(EXIT_FAILURE);
        }

        // close socket
        close(new_sockfd);
    }

    close(sockfd);
    return 0;
}