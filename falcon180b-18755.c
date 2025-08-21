//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/time.h>
#include <unistd.h>
#include <errno.h>

#define MAX_DATA_SIZE 1024
#define PORT 8080
#define SERVER_IP "127.0.0.1"
#define QOS_THRESHOLD 10

int main(int argc, char *argv[]) {
    int sockfd, newsockfd, portno;
    struct sockaddr_in serv_addr, cli_addr;
    int opt = 1;
    int addrlen = sizeof(cli_addr);
    char buffer[MAX_DATA_SIZE];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    if (sockfd < 0) {
        fprintf(stderr, "Error creating socket\n");
        exit(EXIT_FAILURE);
    }

    setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = inet_addr(SERVER_IP);
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        fprintf(stderr, "Error binding socket\n");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0) {
        fprintf(stderr, "Error listening on socket\n");
        exit(EXIT_FAILURE);
    }

    while (1) {
        newsockfd = accept(sockfd, (struct sockaddr *)&cli_addr, (socklen_t*)&addrlen);

        if (newsockfd < 0) {
            fprintf(stderr, "Error accepting connection\n");
            exit(EXIT_FAILURE);
        }

        send(newsockfd, "QoS Monitor", strlen("QoS Monitor"), 0);

        while (1) {
            bzero(buffer, MAX_DATA_SIZE);

            if (recv(newsockfd, buffer, MAX_DATA_SIZE, 0) < 0) {
                fprintf(stderr, "Error receiving data\n");
                exit(EXIT_FAILURE);
            }

            if (strcmp(buffer, "QoS Data") == 0) {
                break;
            }
        }

        int qos_data = atoi(buffer);

        if (qos_data > QOS_THRESHOLD) {
            send(newsockfd, "QoS Threshold Exceeded", strlen("QoS Threshold Exceeded"), 0);
        } else {
            send(newsockfd, "QoS Threshold Not Exceeded", strlen("QoS Threshold Not Exceeded"), 0);
        }

        close(newsockfd);
    }

    return 0;
}