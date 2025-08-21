//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_CONNECTIONS 100

struct connection {
    int sock;
    struct sockaddr_in server_addr;
    char *host;
    int port;
};

void init_connection(struct connection *con) {
    con->sock = socket(AF_INET, SOCK_STREAM, 0);
    memset(&con->server_addr, 0, sizeof(struct sockaddr_in));
    con->server_addr.sin_family = AF_INET;
    con->host = malloc(INET_ADDRSTRLEN);
    con->port = -1;
}

void cleanup_connection(struct connection *con) {
    close(con->sock);
    free(con->host);
}

int main(int argc, char **argv) {
    struct connection connections[MAX_CONNECTIONS];
    int i, j;

    if (argc < 2) {
        printf("Usage: %s <target_ip>\n", argv[0]);
        return 1;
    }

    for (i = 0; i < MAX_CONNECTIONS; i++) {
        init_connection(&connections[i]);
    }

    for (i = 0; i < MAX_CONNECTIONS; i++) {
        connections[i].host = argv[1];
        connections[i].port = random() % PORT_RANGE + 1;
        connect(connections[i].sock, (struct sockaddr *)&connections[i].server_addr, sizeof(struct sockaddr_in));
        printf("Connected to %s on port %d\n", connections[i].host, connections[i].port);
    }

    for (j = 0; j < MAX_CONNECTIONS; j++) {
        if (listen(connections[j].sock, 1) < 0) {
            perror("listen");
            cleanup_connection(&connections[j]);
        }
    }

    for (j = 0; j < MAX_CONNECTIONS; j++) {
        if (accept(connections[j].sock, NULL, NULL) < 0) {
            perror("accept");
            cleanup_connection(&connections[j]);
        }
    }

    for (j = 0; j < MAX_CONNECTIONS; j++) {
        close(connections[j].sock);
    }

    return 0;
}