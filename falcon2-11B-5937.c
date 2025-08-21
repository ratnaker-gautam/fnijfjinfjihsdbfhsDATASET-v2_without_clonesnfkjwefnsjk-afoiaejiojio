//Falcon2-11B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(void) {
    struct sockaddr_in server_addr;
    int sockfd, bytes_sent = 0, bytes_recv = 0;
    int addrlen = sizeof(server_addr);

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Error creating socket");
        return 1;
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(5000);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error connecting to server");
        return 1;
    }

    while (1) {
        sleep(1);

        if (send(sockfd, "QoS stats", 11, 0) < 0) {
            perror("Error sending message to server");
            return 1;
        }

        if (recv(sockfd, &bytes_sent, sizeof(bytes_sent), 0) < 0) {
            perror("Error receiving message from server");
            return 1;
        }

        if (send(sockfd, "QoS stats", 11, 0) < 0) {
            perror("Error sending message to server");
            return 1;
        }

        if (recv(sockfd, &bytes_recv, sizeof(bytes_recv), 0) < 0) {
            perror("Error receiving message from server");
            return 1;
        }

        printf("Sent: %d bytes\nReceived: %d bytes\n", bytes_sent, bytes_recv);
    }

    return 0;
}