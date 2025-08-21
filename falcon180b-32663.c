//Falcon-180B DATASET v1.0 Category: Chess engine ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket, valread, sd;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[BUFFER_SIZE];

    sd = socket(AF_INET, SOCK_STREAM, 0);

    if (sd == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&serv_addr, '0', sizeof(serv_addr));

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(sd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    listen(sd, 3);

    while (1) {
        client_socket = accept(sd, (struct sockaddr *)&cli_addr, sizeof(cli_addr));

        if (client_socket < 0) {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Connection established with client\n");

        send(client_socket, "Welcome to the chess game\n", strlen("Welcome to the chess game\n"), 0);

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);

            valread = read(client_socket, buffer, BUFFER_SIZE);

            if (valread <= 0) {
                printf("Client disconnected\n");
                close(client_socket);
                break;
            }

            printf("Received message from client: %s\n", buffer);

            send(client_socket, "Hello, how are you?\n", strlen("Hello, how are you?\n"), 0);
        }
    }

    close(sd);

    return 0;
}