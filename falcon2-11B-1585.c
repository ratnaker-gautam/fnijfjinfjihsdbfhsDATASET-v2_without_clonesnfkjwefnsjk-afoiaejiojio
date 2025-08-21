//Falcon2-11B DATASET v1.0 Category: Electronic Voting System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int server_fd, new_socket, valread;
    struct sockaddr_in server_addr, client_addr;
    int yes = 1;
    int i;

    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <IP>\n", argv[0]);
        exit(1);
    }

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == -1)
        error("ERROR opening socket");

    bzero((char *) &server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    server_addr.sin_port = htons(8888);

    if (connect(server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0)
        error("ERROR connecting");

    for (i = 0; i < 10; i++) {
        if ((new_socket = accept(server_fd, (struct sockaddr *) &client_addr, (socklen_t *) &valread)) < 0)
            error("ERROR on accept");

        if (fork() == 0) {
            close(new_socket);
            char buffer[1024];
            printf("You are connected to server\n");
            fgets(buffer, 1024, stdin);
            printf("You have entered %s\n", buffer);
            close(0);
            dup(new_socket);
            close(1);
            dup(new_socket);
            close(2);
            close(new_socket);
            printf("Done!\n");
            exit(0);
        }
    }

    return 0;
}