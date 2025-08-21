//LLAMA2-13B DATASET v1.0 Category: Firewall ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/ip.h>
#include <arpa/inet.h>

#define MAX_CONN 1024
#define MAX_PACKET 1024

struct connection {
    int sock;
    char *ip;
    char *port;
    struct connection *next;
};

void add_connection(struct connection *head, int sock, char *ip, char *port) {
    struct connection *new_conn = (struct connection *)malloc(sizeof(struct connection));
    new_conn->sock = sock;
    new_conn->ip = ip;
    new_conn->port = port;
    new_conn->next = head;
    head = new_conn;
}

void remove_connection(struct connection *head, int sock) {
    struct connection *current = head;
    struct connection *prev = NULL;

    while (current != NULL) {
        if (current->sock == sock) {
            if (prev == NULL) {
                head = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            return;
        }
        prev = current;
        current = current->next;
    }
}

void handle_packet(struct connection *head, char *packet) {
    struct connection *current = head;

    while (current != NULL) {
        if (current->port == packet[0]) {
            char *ip = packet + 1;
            int len = strlen(ip);
            int port = atoi(ip);

            if (port == current->port) {
                printf("Connection accepted from %s:%d\n", current->ip, current->port);
                add_connection(head, current->sock, current->ip, current->port);
                return;
            }
        }
        current = current->next;
    }
}

int main() {
    struct connection *head = NULL;
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    char packet[MAX_PACKET];

    while (1) {
        recvfrom(sock, packet, MAX_PACKET, 0, NULL, NULL);
        handle_packet(head, packet);
    }

    return 0;
}