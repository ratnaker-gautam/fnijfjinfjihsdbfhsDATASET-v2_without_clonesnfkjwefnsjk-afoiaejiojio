//LLAMA2-13B DATASET v1.0 Category: Error handling ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <signal.h>

#define PORT 8080

void sigint_handler(int sig) {
    printf("Caught signal %d, shutting down...\n", sig);
    exit(0);
}

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("binding failed");
        exit(1);
    }

    if (listen(sock, 3) < 0) {
        perror("listening failed");
        exit(1);
    }

    printf("Listening for incoming connections...\n");

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        char buffer[1024];
        read(client_sock, buffer, 1024);
        printf("Received message: %s\n", buffer);

        // handle request here

        close(client_sock);
    }

    return 0;
}