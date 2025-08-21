//LLAMA2-13B DATASET v1.0 Category: Database querying ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

struct disco_db_node {
    char *name;
    int port;
    struct sockaddr_in address;
};

struct disco_db_query {
    char *query;
    struct disco_db_node *node;
};

int main(int argc, char **argv) {
    struct disco_db_node nodes[3];
    struct disco_db_query queries[3];
    int sockets[3];
    int i, j;

    // Initialize nodes
    nodes[0].name = "Node 1";
    nodes[0].port = 8081;
    nodes[0].address.sin_family = AF_INET;
    nodes[0].address.sin_addr.s_addr = inet_addr("192.168.1.1");

    nodes[1].name = "Node 2";
    nodes[1].port = 8082;
    nodes[1].address.sin_family = AF_INET;
    nodes[1].address.sin_addr.s_addr = inet_addr("192.168.1.2");

    nodes[2].name = "Node 3";
    nodes[2].port = 8083;
    nodes[2].address.sin_family = AF_INET;
    nodes[2].address.sin_addr.s_addr = inet_addr("192.168.1.3");

    // Initialize queries
    queries[0].query = "SELECT * FROM table1 WHERE id = 1";
    queries[0].node = &nodes[0];

    queries[1].query = "SELECT * FROM table2 WHERE name = 'John'";
    queries[1].node = &nodes[1];

    queries[2].query = "SELECT * FROM table3 WHERE age > 30";
    queries[2].node = &nodes[2];

    // Initialize sockets
    for (i = 0; i < 3; i++) {
        sockets[i] = socket(AF_INET, SOCK_STREAM, 0);
    }

    // Connect to nodes
    for (i = 0; i < 3; i++) {
        connect(sockets[i], (struct sockaddr *)&nodes[i].address, sizeof(nodes[i].address));
    }

    // Send queries to nodes
    for (i = 0; i < 3; i++) {
        send(sockets[i], queries[i].query, strlen(queries[i].query), 0);
    }

    // Receive results from nodes
    for (i = 0; i < 3; i++) {
        recv(sockets[i], &queries[i].query, BUFFER_SIZE, 0);
    }

    // Print results
    for (i = 0; i < 3; i++) {
        printf("%s\n", queries[i].query);
    }

    return 0;
}