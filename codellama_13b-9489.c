//Code Llama-13B DATASET v1.0 Category: Drone Remote Control ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8888
#define BUFFER_SIZE 1024

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {
    int sock, new_sock;
    struct sockaddr_in server, client;
    char buffer[BUFFER_SIZE];
    int n;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        error("Error creating socket");
    }

    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(PORT);

    if (bind(sock, (struct sockaddr *)&server, sizeof(server)) < 0) {
        error("Error binding to port");
    }

    listen(sock, 3);

    while (1) {
        new_sock = accept(sock, (struct sockaddr *)&client, &n);
        if (new_sock < 0) {
            error("Error accepting connection");
        }

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            n = read(new_sock, buffer, BUFFER_SIZE);
            if (n < 0) {
                error("Error reading from socket");
            }

            if (n == 0) {
                break;
            }

            printf("Client message: %s\n", buffer);

            n = write(new_sock, buffer, n);
            if (n < 0) {
                error("Error writing to socket");
            }
        }

        close(new_sock);
    }

    close(sock);
    return 0;
}