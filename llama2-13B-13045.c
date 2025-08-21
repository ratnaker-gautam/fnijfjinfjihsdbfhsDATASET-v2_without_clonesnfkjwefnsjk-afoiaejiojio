//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENTS 10
#define PORT 8080

struct client {
    int sock;
    char name[50];
    int x;
    int y;
};

int main(int argc, char *argv[]) {
    int master_sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in master_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(master_sock, (struct sockaddr *)&master_addr, sizeof(master_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(master_sock, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(1);
    }

    printf("Listening for connections...\n");

    while (1) {
        struct client client;
        socklen_t client_len = sizeof(client);
        int client_sock = accept(master_sock, (struct sockaddr *)&client, &client_len);

        printf("Connection from %s\n", client.name);

        // Handle client messages
        while (1) {
            char message[1024];
            int bytes_read = read(client_sock, message, 1024);
            if (bytes_read < 0) {
                perror("read failed");
                break;
            }

            printf("Client message: %s\n", message);

            // Send back a response
            char response[1024];
            sprintf(response, "Hello, %s!", client.name);
            send(client_sock, response, strlen(response), 0);
        }

        close(client_sock);
    }

    return 0;
}