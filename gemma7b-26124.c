//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define MAX_BUFFER_SIZE 1024

typedef struct ProxyNode {
  struct ProxyNode* next;
  char* hostname;
  int port;
  int connection_fd;
  int is_active;
} ProxyNode;

ProxyNode* proxy_head = NULL;

void add_proxy_node(char* hostname, int port, int connection_fd) {
  ProxyNode* new_node = malloc(sizeof(ProxyNode));
  new_node->hostname = strdup(hostname);
  new_node->port = port;
  new_node->connection_fd = connection_fd;
  new_node->is_active = 1;
  new_node->next = NULL;

  if (proxy_head == NULL) {
    proxy_head = new_node;
  } else {
    ProxyNode* current = proxy_head;
    while (current->next) {
      current = current->next;
    }
    current->next = new_node;
  }
}

void handle_client_request(int client_fd) {
  char buffer[MAX_BUFFER_SIZE];
  int read_size = read(client_fd, buffer, MAX_BUFFER_SIZE);

  if (read_size > 0) {
    for (ProxyNode* node = proxy_head; node; node++) {
      if (node->is_active) {
        int connection_fd = socket(AF_INET, SOCK_STREAM, htons(node->port));
        connect(connection_fd, node->hostname, sizeof(node->hostname));

        write(connection_fd, buffer, read_size);
        read_size = read(connection_fd, buffer, MAX_BUFFER_SIZE);

        write(client_fd, buffer, read_size);

        close(connection_fd);
      }
    }
  }

  close(client_fd);
}

int main() {
  int listen_fd = socket(AF_INET, SOCK_STREAM, htons(8080));
  bind(listen_fd, NULL, 0);

  while (1) {
    int client_fd = accept(listen_fd, NULL, NULL);
    handle_client_request(client_fd);
  }

  return 0;
}