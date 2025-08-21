//Falcon-180B DATASET v1.0 Category: Networking ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, new_socket, client_socket[MAX_CLIENTS], max_client, addrlen;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    srand(time(NULL));
    max_client = 0;

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("socket failed");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(server_socket, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Server is listening on port %d\n", PORT);

    while (1) {
        addrlen = sizeof(client_addr);
        if ((new_socket = accept(server_socket, (struct sockaddr *)&client_addr, &addrlen)) < 0) {
            perror("accept failed");
            exit(1);
        }

        if (max_client >= MAX_CLIENTS) {
            send(new_socket, "Server is full. Please try again later.\n", 45, 0);
            close(new_socket);
            continue;
        }

        for (int i = 0; i < MAX_CLIENTS; i++) {
            if (client_socket[i] == 0) {
                client_socket[i] = new_socket;
                max_client++;
                break;
            }
        }

        send(new_socket, "Welcome to the server!\n", 23, 0);
    }

    return 0;
}