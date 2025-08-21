//LLAMA2-13B DATASET v1.0 Category: Email Client ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/select.h>
#include <sys/types.h>

#define PORT 25
#define MAX_CLIENTS 10
#define MAX_MESSAGE_LENGTH 1024

struct client {
    int sock;
    char name[50];
};

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    if (listen(sock, MAX_CLIENTS) < 0) {
        perror("listen failed");
        exit(1);
    }

    while (1) {
        struct client client;
        int client_sock;

        if ((client_sock = accept(sock, (struct sockaddr *)NULL, NULL)) < 0) {
            perror("accept failed");
            continue;
        }

        printf("New client connected from IP address %s\n", inet_ntoa(server_addr.sin_addr));

        // Handle incoming messages from clients
        while (1) {
            char message[MAX_MESSAGE_LENGTH];
            if (read(client_sock, message, MAX_MESSAGE_LENGTH) < 0) {
                perror("read failed");
                break;
            }

            printf("Received message from client: %s\n", message);

            // Send the message to other clients
            for (int i = 0; i < MAX_CLIENTS; i++) {
                if (i != client_sock) {
                    if (send(i, message, strlen(message), 0) < 0) {
                        perror("send failed");
                    }
                }
            }
        }

        // Close the client socket
        close(client_sock);
    }

    return 0;
}