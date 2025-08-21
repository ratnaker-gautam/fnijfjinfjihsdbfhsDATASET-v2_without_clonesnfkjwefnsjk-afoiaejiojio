//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_CONNECTIONS 5
#define MAX_MESSAGE_LENGTH 1024

struct client_connection {
    int sock;
    char client_name[50];
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        exit(EXIT_FAILURE);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind() failed");
        exit(EXIT_FAILURE);
    }

    listen(sock, MAX_CLIENT_CONNECTIONS);

    printf("Listening for incoming connections...\n");

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("accept() failed");
        exit(EXIT_FAILURE);
    }

    char client_name[50];
    recvfrom(client_sock, client_name, 50, 0, NULL, NULL);

    printf("Connection from %s established!\n", client_name);

    while (1) {
        char message[MAX_MESSAGE_LENGTH];
        recvfrom(client_sock, message, MAX_MESSAGE_LENGTH, 0, NULL, NULL);

        printf("Received message from %s: %s\n", client_name, message);

        char* message_to_send = "Hello, world!";
        sendto(client_sock, message_to_send, strlen(message_to_send), 0,
                 (struct sockaddr *)&server_addr, sizeof(server_addr));
    }

    close(client_sock);

    return 0;
}