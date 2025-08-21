//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/time.h>
#include <unistd.h>

#define MAX_PKT_SIZE 1500

typedef struct {
    int sock;
    struct sockaddr_in server_addr;
    int opt;
    char buffer[MAX_PKT_SIZE];
} client_info;

void set_socket_options(int sock) {
    int optval = 1;
    setsockopt(sock, IPPROTO_TCP, TCP_NODELAY, &optval, sizeof(optval));
}

int create_socket(client_info* client) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        return -1;
    }

    set_socket_options(sock);

    memset(&(client->server_addr), 0, sizeof(client->server_addr));
    client->server_addr.sin_family = AF_INET;
    client->server_addr.sin_port = htons(12345);
    inet_pton(AF_INET, "127.0.0.1", &(client->server_addr.sin_addr));

    if (connect(sock, (struct sockaddr*)&(client->server_addr), sizeof(client->server_addr)) == -1) {
        printf("Error connecting to server\n");
        close(sock);
        return -1;
    }

    client->sock = sock;
    return 0;
}

int send_packet(client_info* client, char* data, int size) {
    int sent = send(client->sock, data, size, 0);
    if (sent == -1) {
        printf("Error sending packet\n");
        close(client->sock);
        return -1;
    }
    return sent;
}

int receive_packet(client_info* client) {
    memset(client->buffer, 0, MAX_PKT_SIZE);
    int received = recv(client->sock, client->buffer, MAX_PKT_SIZE, 0);
    if (received == -1) {
        printf("Error receiving packet\n");
        close(client->sock);
        return -1;
    }
    return received;
}

int main() {
    client_info client;

    if (create_socket(&client) == -1) {
        return -1;
    }

    while (1) {
        char* data = "Hello, World!";
        int size = strlen(data);

        int sent = send_packet(&client, data, size);
        if (sent == -1) {
            break;
        }

        usleep(100000); // Wait for 100ms

        int received = receive_packet(&client);
        if (received == -1) {
            break;
        }

        printf("Received packet of size %d\n", received);
    }

    close(client.sock);
    return 0;
}