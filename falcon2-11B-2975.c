//Falcon2-11B DATASET v1.0 Category: Mailing list manager ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netdb.h>

#define PORT 8080
#define MAX_SIZE 1024

int main() {
    int sockfd, portno, new_socket;
    struct sockaddr_in serv_addr;
    struct sockaddr_in cli_addr;
    char buffer[MAX_SIZE];
    int len, n;
    int yes = 1;

    if ((sockfd = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    bzero((char *) &serv_addr, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sockfd, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) == -1) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sockfd, 5) == -1) {
        perror("listen failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        portno = accept(sockfd, (struct sockaddr *) &cli_addr, (socklen_t *) &len);
        if (portno == -1) {
            perror("accept failed");
            continue;
        }

        if ((new_socket = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
            perror("socket failed");
            continue;
        }

        if (connect(new_socket, (struct sockaddr *) &cli_addr, len) == -1) {
            perror("connect failed");
            close(new_socket);
            continue;
        }

        while ((n = recv(new_socket, buffer, MAX_SIZE, 0)) > 0) {
            printf("Client: %s\n", buffer);
        }

        if (n == -1) {
            perror("recv failed");
            close(new_socket);
            close(portno);
            continue;
        }

        printf("Server: %s\n", buffer);

        send(new_socket, "Thank you for connecting!", strlen("Thank you for connecting!") + 1, 0);

        close(new_socket);
        close(portno);
    }

    close(sockfd);
    return 0;
}