//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, client_sock;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(sock, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    while (1) {
        socklen_t client_len;
        client_sock = accept(sock, (struct sockaddr *)&client_addr, &client_len);
        if (client_sock == -1) {
            printf("Error accepting connection\n");
            exit(1);
        }

        printf("Client connected with IP: %s and port: %d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_received = recv(client_sock, buffer, BUFFER_SIZE, 0);

            if (bytes_received <= 0) {
                printf("Client disconnected\n");
                break;
            }

            printf("Received message: %s\n", buffer);

            if (strcmp(buffer, "turn on lights") == 0) {
                printf("Turning on lights\n");
                send(client_sock, "Lights turned on", strlen("Lights turned on"), 0);
            } else if (strcmp(buffer, "turn off lights") == 0) {
                printf("Turning off lights\n");
                send(client_sock, "Lights turned off", strlen("Lights turned off"), 0);
            } else if (strcmp(buffer, "lock door") == 0) {
                printf("Locking door\n");
                send(client_sock, "Door locked", strlen("Door locked"), 0);
            } else if (strcmp(buffer, "unlock door") == 0) {
                printf("Unlocking door\n");
                send(client_sock, "Door unlocked", strlen("Door unlocked"), 0);
            }
        }

        close(client_sock);
    }

    return 0;
}