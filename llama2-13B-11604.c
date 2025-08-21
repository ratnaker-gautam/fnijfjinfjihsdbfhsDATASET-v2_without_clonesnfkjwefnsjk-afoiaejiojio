//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_CLIENT_LEN 1024
#define MAX_PACKET_LEN 512

struct client_info {
    int sock;
    char name[MAX_CLIENT_LEN];
};

int main(void) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("Socket creation failed");
        exit(1);
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_port = htons(8080),
        .sin_addr.s_addr = INADDR_ANY
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Binding failed");
        exit(1);
    }

    listen(sock, 3);

    printf("Listening for incoming connections...\n");

    int client_sock = accept(sock, NULL, NULL);
    if (client_sock < 0) {
        perror("Accept failed");
        exit(1);
    }

    struct client_info client;
    bzero(&client, sizeof(client));

    recvfrom(client_sock, (char *)&client.name, MAX_CLIENT_LEN, 0, NULL, NULL);
    printf("Client connected: %s\n", client.name);

    char packet[MAX_PACKET_LEN];
    recvfrom(client_sock, packet, MAX_PACKET_LEN, 0, NULL, NULL);
    printf("Received packet: %s\n", packet);

    char *message = "Hello, curious client!";
    sendto(client_sock, message, strlen(message), 0, (struct sockaddr *)&client.name, sizeof(client.name));

    close(client_sock);

    return 0;
}