//Falcon-180B DATASET v1.0 Category: Networking ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10

int main() {
    int sd, new_sd;
    struct sockaddr_in serv_addr, cli_addr;
    socklen_t clilen;
    char buffer[1024];

    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd < 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(sd, BACKLOG) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    clilen = sizeof(cli_addr);
    while (1) {
        new_sd = accept(sd, (struct sockaddr *)&cli_addr, &clilen);
        if (new_sd < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Connection accepted on socket %d\n", new_sd);

        while (1) {
            memset(buffer, 0, sizeof(buffer));
            if (recv(new_sd, buffer, sizeof(buffer), 0) <= 0) {
                printf("Client disconnected\n");
                close(new_sd);
                break;
            }

            int response_code = 200;
            int content_length = strlen(buffer);

            char response[1024];
            sprintf(response, "HTTP/1.1 %d OK\r\nContent-Length: %d\r\n\r\n%s", response_code, content_length, buffer);

            send(new_sd, response, strlen(response), 0);
        }
    }

    close(sd);
    return 0;
}