//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_PORTS 65535
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage:./port_scanner <IP Address>\n");
        return 1;
    }

    char *ip_address = argv[1];
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }

    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    inet_pton(AF_INET, ip_address, &server.sin_addr);
    server.sin_port = htons(1);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to %s\n", ip_address);
        close(sock);
        return 1;
    }

    close(sock);

    for (int i = 1; i <= MAX_PORTS; i++) {
        pid_t pid = fork();

        if (pid == -1) {
            printf("Error forking\n");
            return 1;
        } else if (pid == 0) {
            char port[6];
            sprintf(port, "%d", i);

            struct sockaddr_in client;
            memset(&client, 0, sizeof(client));
            client.sin_family = AF_INET;
            inet_pton(AF_INET, ip_address, &client.sin_addr);
            client.sin_port = htons(i);

            sock = socket(AF_INET, SOCK_STREAM, 0);

            if (sock == -1) {
                printf("Error creating socket for port %s\n", port);
                exit(1);
            }

            if (connect(sock, (struct sockaddr *)&client, sizeof(client)) == 0) {
                printf("Port %s is open\n", port);
                close(sock);
                exit(0);
            } else {
                printf("Port %s is closed\n", port);
                close(sock);
                exit(1);
            }
        }
    }

    for (int i = 0; i < MAX_PORTS; i++) {
        wait(NULL);
    }

    return 0;
}