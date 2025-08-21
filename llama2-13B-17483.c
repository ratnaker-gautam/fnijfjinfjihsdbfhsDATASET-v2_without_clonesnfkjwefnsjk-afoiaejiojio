//LLAMA2-13B DATASET v1.0 Category: Client Server Application ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct server_data {
    int sock;
    int num_clients;
    struct sockaddr_in server_addr;
};

void init_server(struct server_data *data) {
    data->sock = socket(AF_INET, SOCK_STREAM, 0);
    data->num_clients = 0;
    memset(&data->server_addr, 0, sizeof(struct sockaddr_in));
    data->server_addr.sin_family = AF_INET;
    data->server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &data->server_addr.sin_addr);
}

void serve_client(struct server_data *data) {
    socklen_t client_len = sizeof(struct sockaddr_in);
    struct sockaddr_in client_addr;
    int client_sock = accept(data->sock, (struct sockaddr *)&client_addr, &client_len);
    printf("New client connected from %s\n", inet_ntoa(client_addr.sin_addr));
    data->num_clients++;
    serve_client_requests(data, client_sock);
    close(client_sock);
}

void serve_client_requests(struct server_data *data, int client_sock) {
    char buffer[1024];
    int n = read(client_sock, buffer, 1024);
    if (n > 0) {
        printf("Client message: %s\n", buffer);
        send(client_sock, "Hello, client!", 13, 0);
    }
    close(client_sock);
}

int main(int argc, char *argv[]) {
    struct server_data data;
    init_server(&data);
    listen(data.sock, 3);
    while (1) {
        serve_client(&data);
    }
    close(data.sock);
    return 0;
}