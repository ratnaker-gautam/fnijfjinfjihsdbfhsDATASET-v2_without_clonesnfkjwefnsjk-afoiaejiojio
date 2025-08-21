//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <string.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket, client_socket[MAX_CLIENTS], max_clients = 0, client_length, valread, sd;
    struct sockaddr_in server_addr, client_addr[MAX_CLIENTS];

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8000);

    if ((server_socket = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        printf("Error creating socket\n");
        exit(1);
    }

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(server_socket, 5) < 0) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server is listening on port 8000\n");

    while (1) {
        for (int i = 0; i < MAX_CLIENTS; i++) {
            client_length = sizeof(client_addr[i]);
            if ((client_socket[i] = accept(server_socket, (struct sockaddr *)&client_addr[i], (socklen_t*)&client_length)) < 0) {
                printf("Error accepting connection\n");
                exit(1);
            }

            printf("Client %d connected\n", i+1);
            fflush(stdout);

            if (fork() == 0) {
                close(server_socket);
                char buffer[BUFFER_SIZE];

                while ((valread = read(client_socket[i], buffer, BUFFER_SIZE)) > 0) {
                    for (int j = 0; j < valread; j++) {
                        buffer[j] ^= 0x20;
                    }
                    write(client_socket[i], buffer, valread);
                }

                close(client_socket[i]);
                exit(0);
            }

            close(client_socket[i]);
        }
    }

    return 0;
}