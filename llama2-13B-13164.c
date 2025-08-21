//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: calm
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>

#define PORT_RANGE 1024 - 65535

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        return 1;
    }

    struct sockaddr_in server_addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(8080)
    };

    if (bind(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind failed");
        return 1;
    }

    listen(sock, 3);

    printf("Listening on port 8080...\n");

    while (1) {
        int client_sock = accept(sock, NULL, NULL);
        if (client_sock < 0) {
            perror("accept failed");
            continue;
        }

        char buffer[1024];
        int bytes_read = read(client_sock, buffer, 1024);
        if (bytes_read < 0) {
            perror("read failed");
            close(client_sock);
            continue;
        }

        // Check if the client is trying to connect to a forbidden port
        if (strstr(buffer, "CONNECT / forbidden") != NULL) {
            close(client_sock);
            printf("Connection refused: attempting to connect to forbidden port\n");
            continue;
        }

        // Allow only traffic to port 80 and 443
        if (strstr(buffer, "CONNECT /80") != NULL || strstr(buffer, "CONNECT /443") != NULL) {
            char *uri = strtok(buffer, " ");
            char *host = strtok(NULL, " ");
            char *method = strtok(NULL, " ");
            int port = atoi(host);
            if (port != 80 && port != 443) {
                close(client_sock);
                printf("Connection refused: invalid port %d\n", port);
                continue;
            }

            printf("Connection allowed: %s %s %s\n", uri, host, method);
        } else {
            close(client_sock);
            printf("Connection refused: invalid request\n");
        }
    }

    close(sock);
    return 0;
}