//Falcon-180B DATASET v1.0 Category: Socket programming ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define TRUE 1
#define FALSE 0
#define PORT 8080
#define BACKLOG 10
#define BUFFERSIZE 1024

int main(int argc, char *argv[]) {
    int sd, new_sd;
    struct sockaddr_in address;
    struct sockaddr_in client_address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFERSIZE];

    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(sd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(sd, BACKLOG) < 0) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        printf("Waiting for connections...\n");
        addrlen = sizeof(client_address);
        new_sd = accept(sd, (struct sockaddr *)&client_address, &addrlen);

        if (new_sd < 0) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        printf("Connection accepted.\n");

        while (TRUE) {
            memset(buffer, 0, BUFFERSIZE);
            int bytes_received = recv(new_sd, buffer, BUFFERSIZE, 0);

            if (bytes_received <= 0) {
                if (bytes_received == 0) {
                    printf("Connection closed by client.\n");
                } else {
                    perror("recv");
                }

                close(new_sd);
                break;
            }

            printf("Received message: %s", buffer);

            if (send(new_sd, buffer, BUFFERSIZE, 0) < 0) {
                perror("send");
            }
        }
    }

    close(sd);
    return 0;
}