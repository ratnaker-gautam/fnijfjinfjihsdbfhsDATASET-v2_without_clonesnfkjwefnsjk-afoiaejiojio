//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_MSG_SIZE 1024
#define SERVER_PORT 8080
#define SERVER_ADDR "127.0.0.1"

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char send_data[MAX_MSG_SIZE];
    char recv_data[MAX_MSG_SIZE];
    int n;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("Error: Cannot create socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);
    inet_pton(AF_INET, SERVER_ADDR, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("Error: Cannot connect to server\n");
        exit(1);
    }

    while (1) {
        printf("Enter message to send: ");
        fgets(send_data, MAX_MSG_SIZE, stdin);
        send_data[strcspn(send_data, "\n")] = '\0';
        n = send(sock, send_data, strlen(send_data), 0);
        if (n < 0) {
            printf("Error: Cannot send message\n");
            exit(1);
        }

        n = recv(sock, recv_data, MAX_MSG_SIZE, 0);
        if (n < 0) {
            printf("Error: Cannot receive message\n");
            exit(1);
        }

        printf("Received message: %s\n", recv_data);
    }

    close(sock);
    return 0;
}