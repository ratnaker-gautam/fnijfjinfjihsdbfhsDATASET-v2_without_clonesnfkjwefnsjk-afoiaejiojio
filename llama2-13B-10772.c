//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_PACKET_LEN 4096

struct client_data {
    int sock;
    char name[MAX_CLIENT_LEN];
    char message[MAX_PACKET_LEN];
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        return 1;
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    listen(sock, 5);

    struct client_data *client_data;
    while (1) {
        client_data = malloc(sizeof(struct client_data));
        if (client_data == NULL) {
            perror("malloc failed");
            return 1;
        }

        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            free(client_data);
            continue;
        }

        printf("New client connected: %s\n", client_data->name);

        while (1) {
            int recv_len = recv(client_sock, client_data->message, MAX_PACKET_LEN, 0);
            if (recv_len < 0) {
                perror("recv failed");
                break;
            }

            char *message = client_data->message;
            printf("Received message from client: %s\n", message);

            // Do something with the message
            // ...

            int send_len = send(client_sock, "Hello, client!", 13, 0);
            if (send_len < 0) {
                perror("send failed");
                break;
            }

            printf("Sent message to client: %s\n", message);
        }

        free(client_data);
    }

    close(sock);
    return 0;
}