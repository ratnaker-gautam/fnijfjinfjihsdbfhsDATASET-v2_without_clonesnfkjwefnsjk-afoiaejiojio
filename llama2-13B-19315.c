//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LENGTH 1024
#define MAX_SERVER_LENGTH 2048

struct client_data {
    char name[MAX_CLIENT_LENGTH];
    char message[MAX_CLIENT_LENGTH];
};

struct server_data {
    char greeting[MAX_SERVER_LENGTH];
};

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = inet_addr("127.0.0.1")
    };

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect failed");
        exit(1);
    }

    struct client_data client_data;
    memset(&client_data, 0, sizeof(client_data));

    while (1) {
        printf("Client: ");
        fgets(client_data.message, MAX_CLIENT_LENGTH, stdin);
        if (client_data.message[0] == '\n') {
            break;
        }

        struct server_data server_data;
        memset(&server_data, 0, sizeof(server_data));

        // Server: Hello, client!
        printf("Server: Hello, %s!\n", client_data.name);

        // Server sends message to client
        send(sock, "Hello, client!", 13, 0);

        // Client receives message from server
        recv(sock, client_data.message, MAX_CLIENT_LENGTH, 0);

        // Client sends message to server
        send(sock, client_data.message, strlen(client_data.message), 0);
    }

    close(sock);
    return 0;
}