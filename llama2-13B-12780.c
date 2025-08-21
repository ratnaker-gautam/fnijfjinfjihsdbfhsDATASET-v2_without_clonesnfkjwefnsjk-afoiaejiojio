//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024 // range of ports to scan, inclusive
#define MAX_CONNECTIONS 1024 // maximum number of connections to make

struct connection {
    int sock; // socket for the connection
    struct sockaddr_in addr; // address of the connected host
    char *host; // hostname of the connected host
    int port; // port number of the connected host
};

void init_connections(struct connection *connections, int max_connections) {
    int i;
    for (i = 0; i < max_connections; i++) {
        connections[i].sock = -1;
        connections[i].addr.sin_family = AF_INET;
        connections[i].addr.sin_port = htons(0);
        connections[i].host = NULL;
        connections[i].port = 0;
    }
}

int scan_ports(struct connection *connections, int max_connections, int port_range) {
    int i, j, found = 0;
    for (i = 0; i < max_connections; i++) {
        if (connections[i].sock < 0) {
            // try to connect to a random port within the range
            int port = rand() % port_range + 1;
            connections[i].addr.sin_port = htons(port);
            found = 1;
            break;
        }
    }
    if (!found) {
        // no more random ports available, exit
        return 0;
    }
    // try to connect to the chosen port
    connections[i].sock = socket(AF_INET, SOCK_STREAM, 0);
    if (connections[i].sock < 0) {
        perror("socket() failed");
        return 0;
    }
    if (connect(connections[i].sock, (struct sockaddr *)&connections[i].addr, sizeof(connections[i].addr)) < 0) {
        perror("connect() failed");
        close(connections[i].sock);
        connections[i].sock = -1;
        return 0;
    }
    // success, add the connection to the list
    connections[i].host = inet_ntoa(connections[i].addr.sin_addr);
    connections[i].port = ntohs(connections[i].addr.sin_port);
    return 1;
}

int main() {
    struct connection connections[MAX_CONNECTIONS];
    init_connections(connections, MAX_CONNECTIONS);
    int port_range = PORT_RANGE;
    int found = scan_ports(connections, MAX_CONNECTIONS, port_range);
    if (found) {
        // print the list of connected hosts and ports
        for (int i = 0; i < MAX_CONNECTIONS; i++) {
            if (connections[i].sock >= 0) {
                printf("%s:%d\n", connections[i].host, connections[i].port);
            }
        }
    } else {
        printf("No open ports found\n");
    }
    return 0;
}