//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/ioctl.h>

#define MAX_BUFFER_SIZE 4096

typedef struct ProxyClient {
    int sockfd;
    char ip[16];
    char host[256];
    char port;
    struct ProxyClient* next;
} ProxyClient;

ProxyClient* proxyClients = NULL;

void addProxyClient(char* ip, char* host, int port) {
    ProxyClient* newClient = (ProxyClient*)malloc(sizeof(ProxyClient));
    newClient->sockfd = -1;
    strcpy(newClient->ip, ip);
    strcpy(newClient->host, host);
    newClient->port = port;
    newClient->next = NULL;

    if (proxyClients == NULL) {
        proxyClients = newClient;
    } else {
        proxyClients->next = newClient;
        proxyClients = newClient;
    }
}

int main() {
    int listenSocketFd = socket(AF_INET, SOCK_STREAM, htons(8080));
    bind(listenSocketFd, NULL, 0);

    while (1) {
        int clientSocketFd = accept(listenSocketFd, NULL, NULL);

        for (ProxyClient* client = proxyClients; client; client = client->next) {
            if (clientSocketFd == client->sockfd) {
                printf("Client connected: %s:%d\n", client->host, client->port);
                break;
            }
        }

        char buffer[MAX_BUFFER_SIZE];
        int readBytes = read(clientSocketFd, buffer, MAX_BUFFER_SIZE);

        if (readBytes > 0) {
            write(clientSocketFd, buffer, readBytes);
        }

        close(clientSocketFd);
    }

    return 0;
}