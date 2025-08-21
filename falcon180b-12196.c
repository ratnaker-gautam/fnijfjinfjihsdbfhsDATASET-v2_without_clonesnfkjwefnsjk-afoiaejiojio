//Falcon-180B DATASET v1.0 Category: TCP/IP Programming ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <time.h>

#define TRUE	1
#define FALSE	0
#define PORT	"8080"
#define MAX	100

int main(int argc, char *argv[]) {
    int sd, client_sd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_size;
    char buffer[MAX];

    sd = socket(AF_INET, SOCK_STREAM, 0);
    if (sd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(atoi(PORT));
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sd, 5) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    while (TRUE) {
        client_size = sizeof(client_addr);
        client_sd = accept(sd, (struct sockaddr *)&client_addr, &client_size);
        if (client_sd == -1) {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        send(client_sd, "Enter your name: ", strlen("Enter your name: "), 0);
        recv(client_sd, buffer, MAX, 0);
        printf("Client %s connected\n", buffer);

        send(client_sd, "Welcome to the chat room, ", strlen("Welcome to the chat room, "), 0);
        send(client_sd, buffer, strlen(buffer), 0);
        send(client_sd, "!\n", strlen("!\n"), 0);

        while (recv(client_sd, buffer, MAX, 0) > 0) {
            printf("%s: %s", buffer, buffer);
        }

        close(client_sd);
    }

    close(sd);
    return 0;
}