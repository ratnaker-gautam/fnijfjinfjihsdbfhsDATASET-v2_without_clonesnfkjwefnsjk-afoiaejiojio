//Falcon2-11B DATASET v1.0 Category: Network Topology Mapper ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 5

void send_to_all(int sockfd, const char* message) {
    int i;
    for (i = 0; i < MAX_CLIENTS; i++) {
        if (i!= sockfd) {
            send(sockfd, message, strlen(message), 0);
        }
    }
}

int main() {
    int sockfd, portno, clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buf[100];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Error opening socket");
        exit(1);
    }

    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(10000);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("Bind failed");
        exit(1);
    }

    listen(sockfd, 5);
    clilen = sizeof(cli_addr);
    portno = 0;

    while (portno < MAX_CLIENTS) {
        sockfd = accept(sockfd, (struct sockaddr *) &cli_addr, &clilen);
        if (sockfd < 0) {
            perror("Accept failed");
            exit(1);
        }

        printf("Client connected on port %d\n", ntohs(cli_addr.sin_port));

        while (1) {
            bzero(buf, sizeof(buf));
            clilen = read(sockfd, buf, sizeof(buf) - 1);
            if (clilen < 0) {
                perror("Read failed");
                exit(1);
            }
            buf[clilen] = '\0';

            printf("Received message: %s\n", buf);
            send_to_all(sockfd, buf);

            bzero(buf, sizeof(buf));
            clilen = write(sockfd, buf, sizeof(buf) - 1);
            if (clilen < 0) {
                perror("Write failed");
                exit(1);
            }

            printf("Sent message: %s\n", buf);
        }
        close(sockfd);
    }

    close(sockfd);
    return 0;
}