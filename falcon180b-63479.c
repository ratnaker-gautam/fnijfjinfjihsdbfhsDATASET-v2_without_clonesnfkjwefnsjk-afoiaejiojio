//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netdb.h>

#define MAX_DATA_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_IP "127.0.0.1"

typedef struct {
    int sock;
    struct sockaddr_in server_addr;
} client_t;

int create_socket(client_t* client) {
    client->sock = socket(AF_INET, SOCK_STREAM, 0);
    if (client->sock == -1) {
        printf("Failed to create socket\n");
        exit(EXIT_FAILURE);
    }
    return 0;
}

int connect_to_server(client_t* client) {
    memset(&client->server_addr, 0, sizeof(client->server_addr));
    client->server_addr.sin_family = AF_INET;
    client->server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_IP, &client->server_addr.sin_addr);

    if (connect(client->sock, (struct sockaddr*)&client->server_addr, sizeof(client->server_addr)) == -1) {
        printf("Failed to connect to server\n");
        exit(EXIT_FAILURE);
    }
    return 0;
}

int send_data(client_t* client, char* data, int len) {
    if (send(client->sock, data, len, 0) == -1) {
        printf("Failed to send data\n");
        exit(EXIT_FAILURE);
    }
    return 0;
}

int receive_data(client_t* client, char* data, int max_len) {
    memset(data, 0, max_len);
    int len = recv(client->sock, data, max_len, 0);
    if (len <= 0) {
        printf("Failed to receive data\n");
        exit(EXIT_FAILURE);
    }
    return len;
}

int main() {
    client_t client;
    create_socket(&client);
    connect_to_server(&client);

    char buffer[MAX_DATA_SIZE];
    int bytes_received;

    while (1) {
        bytes_received = receive_data(&client, buffer, MAX_DATA_SIZE);
        if (bytes_received == 0) {
            break;
        }
        printf("Received: %s\n", buffer);
    }

    close(client.sock);
    return 0;
}