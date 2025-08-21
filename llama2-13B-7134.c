//LLAMA2-13B DATASET v1.0 Category: Syntax parsing ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define MAX_NODES 10
#define MAX_LENGTH 1024

struct node {
    char *name;
    int port;
};

struct packet {
    char *data;
    int length;
};

int main(int argc, char *argv[]) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket failed");
        exit(1);
    }

    struct node nodes[MAX_NODES];
    nodes[0].name = "node1";
    nodes[0].port = 1234;
    nodes[1].name = "node2";
    nodes[1].port = 2345;
    nodes[2].name = "node3";
    nodes[2].port = 3456;

    for (int i = 0; i < MAX_NODES; i++) {
        char address[INET_ADDRSTRLEN];
        inet_pton(AF_INET, nodes[i].name, address);
        struct sockaddr_in sa;
        sa.sin_family = AF_INET;
        sa.sin_port = htons(nodes[i].port);
        sa.sin_addr.s_addr = inet_addr(address);

        if (connect(sock, (struct sockaddr *)&sa, sizeof(sa)) < 0) {
            perror("connect failed");
            exit(1);
        }
    }

    while (1) {
        char buffer[MAX_LENGTH];
        int length = read(sock, buffer, MAX_LENGTH);
        if (length < 0) {
            perror("read failed");
            exit(1);
        }

        struct packet packet;
        packet.data = buffer;
        packet.length = length;

        for (int i = 0; i < MAX_NODES; i++) {
            if (nodes[i].port == packet.length) {
                send(sock, packet.data, packet.length, 0);
                break;
            }
        }
    }

    return 0;
}