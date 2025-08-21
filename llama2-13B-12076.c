//LLAMA2-13B DATASET v1.0 Category: Networking ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

struct node {
    int sock;
    char address[100];
};

void create_node(struct node *node) {
    node->sock = socket(AF_INET, SOCK_STREAM, 0);
    memset(node->address, 0, 100);
}

void send_message(struct node *node, char *message) {
    send(node->sock, message, strlen(message), 0);
}

char *receive_message(struct node *node) {
    char buff[100];
    recv(node->sock, buff, 100, 0);
    return buff;
}

int main() {
    struct node node1, node2, node3;

    create_node(&node1);
    create_node(&node2);
    create_node(&node3);

    char message1[] = "Hello, node1!";
    char message2[] = "Hello, node2!";
    char message3[] = "Hello, node3!";

    send_message(&node1, message1);
    send_message(&node2, message2);
    send_message(&node3, message3);

    char received1 = receive_message(&node1);
    char received2 = receive_message(&node2);
    char received3 = receive_message(&node3);

    printf("Received message from node1: %s\n", received1);
    printf("Received message from node2: %s\n", received2);
    printf("Received message from node3: %s\n", received3);

    close(node1.sock);
    close(node2.sock);
    close(node3.sock);

    return 0;
}