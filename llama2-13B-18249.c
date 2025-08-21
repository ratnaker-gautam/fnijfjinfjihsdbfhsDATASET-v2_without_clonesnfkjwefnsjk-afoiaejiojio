//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CLIENT_LEN 1024

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <IP_ADDRESS>\n", argv[0]);
        return 1;
    }

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket() failed");
        return 2;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    char buffer[MAX_CLIENT_LEN];
    int client_len = recv(sock, buffer, MAX_CLIENT_LEN, 0);
    if (client_len < 0) {
        perror("recv() failed");
        close(sock);
        return 3;
    }

    printf("Client message: %s\n", buffer);

    for (int i = 0; i < PORT_RANGE; i++) {
        struct sockaddr_in client_addr;
        memset(&client_addr, 0, sizeof(client_addr));
        client_addr.sin_family = AF_INET;
        client_addr.sin_port = htons(i + 1);
        inet_pton(AF_INET, "127.0.0.1", &client_addr.sin_addr);

        sock = socket(AF_INET, SOCK_STREAM, 0);
        if (sock < 0) {
            perror("socket() failed");
            continue;
        }

        int connect_result = connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr));
        if (connect_result < 0) {
            perror("connect() failed");
            close(sock);
            continue;
        }

        char send_buffer[MAX_CLIENT_LEN];
        sprintf(send_buffer, "Hello, client %d!", i + 1);
        send(sock, send_buffer, strlen(send_buffer), 0);

        char recv_buffer[MAX_CLIENT_LEN];
        recv(sock, recv_buffer, MAX_CLIENT_LEN, 0);
        printf("Client %d said: %s\n", i + 1, recv_buffer);

        close(sock);
    }

    close(sock);
    return 0;
}