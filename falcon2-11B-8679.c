//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: automated
#include <stdio.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <string.h>
#include <stdlib.h>

int main() {
    int sockfd, portno, n;
    struct sockaddr_in serv_addr;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero(&serv_addr, sizeof(serv_addr));
    portno = 12345;
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(portno);

    if (bind(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (1) {
        int client_fd = accept(sockfd, NULL, NULL);
        if (client_fd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }
        printf("Connection accepted from client\n");

        char buffer[1024];
        bzero(buffer, sizeof(buffer));
        n = read(client_fd, buffer, sizeof(buffer));
        if (n < 0) {
            perror("read");
            exit(EXIT_FAILURE);
        }
        printf("Received data from client: %s\n", buffer);

        if (strstr(buffer, "attack")!= NULL) {
            char response[1024];
            bzero(response, sizeof(response));
            sprintf(response, "Intrusion detected!\n");
            n = write(client_fd, response, sizeof(response));
            if (n < 0) {
                perror("write");
                exit(EXIT_FAILURE);
            }
            printf("Intrusion detected!\n");
        }

        close(client_fd);
    }

    close(sockfd);
    return 0;
}