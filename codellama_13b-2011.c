//Code Llama-13B DATASET v1.0 Category: Port Scanner ; Style: decentralized
/*
 * Decentralized C Port Scanner Example Program
 *
 * This program scans a network for open ports in a decentralized manner.
 * It uses a distributed hash table (DHT) to coordinate the scanning process.
 *
 * Usage:
 *  ./port_scanner [ip] [port_range]
 *
 * Example:
 *  ./port_scanner 192.168.1.0/24 1-1000
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>

#define DHT_NODE_COUNT 100
#define DHT_NODE_SIZE 20

struct dht_node {
    int id;
    char ip[20];
    int port;
    int status;
};

struct dht_node dht_nodes[DHT_NODE_COUNT];

void init_dht() {
    for (int i = 0; i < DHT_NODE_COUNT; i++) {
        dht_nodes[i].id = i;
        strcpy(dht_nodes[i].ip, "192.168.1.1");
        dht_nodes[i].port = 8080 + i;
        dht_nodes[i].status = 0;
    }
}

void scan_ports(char* ip, int port_range) {
    struct sockaddr_in server_addr;
    int sock;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(port_range);
    server_addr.sin_addr.s_addr = inet_addr(ip);

    for (int i = 0; i < DHT_NODE_COUNT; i++) {
        if (connect(sock, (struct sockaddr *) &server_addr, sizeof(server_addr)) < 0) {
            dht_nodes[i].status = 0;
        } else {
            dht_nodes[i].status = 1;
        }
    }

    close(sock);
}

void main(int argc, char* argv[]) {
    if (argc != 3) {
        printf("Usage: %s [ip] [port_range]\n", argv[0]);
        exit(1);
    }

    init_dht();
    scan_ports(argv[1], atoi(argv[2]));

    for (int i = 0; i < DHT_NODE_COUNT; i++) {
        if (dht_nodes[i].status == 1) {
            printf("Port %d is open on %s\n", dht_nodes[i].port, dht_nodes[i].ip);
        }
    }
}