//Falcon2-11B DATASET v1.0 Category: Text processing ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

int main() {
    int server_fd, new_socket, portno, n;
    struct sockaddr_in server_addr, client_addr;
    int opt = 1;

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd < 0) {
        perror("socket failed");
        exit(1);
    }

    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(8080);

    if (bind(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(server_fd, 5);

    while (1) {
        new_socket = accept(server_fd, (struct sockaddr *) &client_addr, (socklen_t *) &n);
        if (new_socket < 0) {
            perror("accept failed");
            exit(1);
        }

        if (fork() == 0) {
            close(server_fd);
            close(new_socket);
            printf("Child process has been created\n");
            sleep(5);
            printf("Child process is done\n");
            exit(0);
        } else {
            close(new_socket);
        }
    }

    return 0;
}