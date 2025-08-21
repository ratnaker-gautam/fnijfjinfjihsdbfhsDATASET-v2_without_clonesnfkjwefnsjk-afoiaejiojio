//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct message {
    char *data;
    int len;
};

int main() {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(PORT),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        exit(1);
    }

    listen(sock, 5);

    struct message client_msg;
    client_msg.data = "Hello, client!";
    client_msg.len = strlen("Hello, client!");

    socklen_t client_len = sizeof(client_msg);
    int client_sock = accept(sock, (struct sockaddr *)NULL, &client_len);
    if (client_sock < 0) {
        perror("accept failed");
        exit(1);
    }

    send(client_sock, client_msg.data, client_msg.len, 0);

    close(client_sock);

    return 0;
}