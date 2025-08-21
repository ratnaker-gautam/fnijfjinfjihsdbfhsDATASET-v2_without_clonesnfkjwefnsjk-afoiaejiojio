//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_LINE 1024
#define BUFFER_SIZE 8192
#define PROXY_PORT 8080

char *proxies[10];
int num_proxies;

void get_proxies() {
    FILE *fp;
    char line[MAX_LINE];
    int i = 0;

    fp = fopen("proxies.txt", "r");
    if (fp == NULL) {
        printf("Error: Unable to open proxies.txt\n");
        exit(1);
    }

    while (fgets(line, MAX_LINE, fp)!= NULL) {
        proxies[i] = strdup(line);
        i++;
        if (i >= 10) {
            break;
        }
    }

    num_proxies = i;
    fclose(fp);
}

int main(int argc, char *argv[]) {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len;
    char buffer[BUFFER_SIZE];

    if (argc!= 3) {
        printf("Usage: %s <host> <port>\n", argv[0]);
        exit(1);
    }

    get_proxies();

    for (int i = 0; i < num_proxies; i++) {
        if (connect(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
            printf("Error: Unable to connect to proxy %s\n", proxies[i]);
            continue;
        }

        printf("Connected to proxy %s\n", proxies[i]);

        if (connect(client_socket, (struct sockaddr *)&client_addr, sizeof(client_addr)) == -1) {
            printf("Error: Unable to connect to %s:%s\n", argv[1], argv[2]);
            close(server_socket);
            continue;
        }

        printf("Connected to %s:%s\n", argv[1], argv[2]);

        while (1) {
            memset(buffer, 0, BUFFER_SIZE);

            if (recv(client_socket, buffer, BUFFER_SIZE, 0) <= 0) {
                printf("Error: Unable to receive data\n");
                close(server_socket);
                close(client_socket);
                exit(1);
            }

            send(server_socket, buffer, strlen(buffer), 0);

            if (recv(server_socket, buffer, BUFFER_SIZE, 0) <= 0) {
                printf("Error: Unable to receive data\n");
                close(server_socket);
                close(client_socket);
                exit(1);
            }

            send(client_socket, buffer, strlen(buffer), 0);
        }
    }

    return 0;
}