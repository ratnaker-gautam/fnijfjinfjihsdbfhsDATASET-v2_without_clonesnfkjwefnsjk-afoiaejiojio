//Falcon2-11B DATASET v1.0 Category: Smart home automation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <string.h>
#include <pthread.h>

int main(int argc, char *argv[]) {
    // Define variables
    int sockfd, n, addrlen;
    struct sockaddr_in servaddr;
    int portno = 12345;
    char buffer[1024];
    int i;
    int light1 = 1;
    int light2 = 0;
    int light3 = 1;
    int light4 = 1;
    int temperature = 25;
    int set_temperature = 0;

    // Create socket
    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("ERROR opening socket");
        exit(EXIT_FAILURE);
    }

    // Bind to port
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("ERROR on binding");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(sockfd, 5) < 0) {
        perror("ERROR on listen");
        exit(EXIT_FAILURE);
    }

    printf("Waiting for incoming connection...\n");

    while (1) {
        // Accept incoming connection
        if ((n = accept(sockfd, (struct sockaddr *)&servaddr, (socklen_t*)&addrlen)) < 0) {
            perror("ERROR on accept");
            exit(EXIT_FAILURE);
        }

        // Receive message from client
        bzero(buffer, sizeof(buffer));
        n = read(sockfd, buffer, sizeof(buffer));

        if (n <= 0) {
            perror("ERROR reading from socket");
            exit(EXIT_FAILURE);
        }

        printf("Received message: %s\n", buffer);

        // Process message

        if (strcmp(buffer, "light1") == 0) {
            printf("Turning light1 on...\n");
            light1 = 1;
        } else if (strcmp(buffer, "light1off") == 0) {
            printf("Turning light1 off...\n");
            light1 = 0;
        } else if (strcmp(buffer, "light2") == 0) {
            printf("Turning light2 on...\n");
            light2 = 1;
        } else if (strcmp(buffer, "light2off") == 0) {
            printf("Turning light2 off...\n");
            light2 = 0;
        } else if (strcmp(buffer, "light3") == 0) {
            printf("Turning light3 on...\n");
            light3 = 1;
        } else if (strcmp(buffer, "light3off") == 0) {
            printf("Turning light3 off...\n");
            light3 = 0;
        } else if (strcmp(buffer, "light4") == 0) {
            printf("Turning light4 on...\n");
            light4 = 1;
        } else if (strcmp(buffer, "light4off") == 0) {
            printf("Turning light4 off...\n");
            light4 = 0;
        } else if (strcmp(buffer, "set_temperature") == 0) {
            printf("Setting temperature to %d degrees...\n", atoi(buffer + 11));
            set_temperature = 1;
        } else {
            printf("Invalid command\n");
        }

        // Send response to client
        if (write(sockfd, "OK", 3) < 0) {
            perror("ERROR writing to socket");
            exit(EXIT_FAILURE);
        }
    }

    return 0;
}