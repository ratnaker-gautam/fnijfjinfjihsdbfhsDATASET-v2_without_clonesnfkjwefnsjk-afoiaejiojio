//Code Llama-13B DATASET v1.0 Category: Chat server ; Style: Linus Torvalds
// Linus Torvalds style C chat server
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define MAX_BUFFER 1024

int main(int argc, char *argv[]) {
    int sock, new_sock;
    socklen_t clilen;
    struct sockaddr_in serv_addr, cli_addr;
    char buffer[MAX_BUFFER];
    int n;

    // create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    // setup server address
    memset((char *) &serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(5000);

    // bind socket to address
    if (bind(sock, (struct sockaddr *) &serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind");
        exit(1);
    }

    // listen for incoming connections
    listen(sock, MAX_CLIENTS);
    clilen = sizeof(cli_addr);

    while (1) {
        // accept incoming connection
        new_sock = accept(sock, (struct sockaddr *) &cli_addr, &clilen);
        if (new_sock < 0) {
            perror("accept");
            exit(1);
        }

        // print client address
        printf("Client connected from %s\n", inet_ntoa(cli_addr.sin_addr));

        // send welcome message
        n = write(new_sock, "Welcome to the chat server!\n", strlen("Welcome to the chat server!\n"));
        if (n < 0) {
            perror("write");
            exit(1);
        }

        // read message from client
        n = read(new_sock, buffer, MAX_BUFFER);
        if (n < 0) {
            perror("read");
            exit(1);
        }

        // print message from client
        printf("%s", buffer);

        // send message back to client
        n = write(new_sock, "You said: ", strlen("You said: "));
        if (n < 0) {
            perror("write");
            exit(1);
        }
        n = write(new_sock, buffer, n);
        if (n < 0) {
            perror("write");
            exit(1);
        }

        // close connection
        close(new_sock);
    }

    return 0;
}