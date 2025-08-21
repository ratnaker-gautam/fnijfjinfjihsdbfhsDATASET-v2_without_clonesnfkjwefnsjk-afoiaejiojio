//Gemma-7B DATASET v1.0 Category: Simple HTTP Proxy ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <unistd.h>

#define BUFFER_SIZE 4096

typedef struct proxy_data {
    int sockfd;
    char ip[256];
    char host[256];
    struct proxy_data *next;
} proxy_data;

proxy_data *proxy_head = NULL;

void add_proxy(char *ip, char *host) {
    proxy_data *new_node = malloc(sizeof(proxy_data));
    strcpy(new_node->ip, ip);
    strcpy(new_node->host, host);
    new_node->sockfd = -1;
    new_node->next = NULL;

    if (proxy_head == NULL) {
        proxy_head = new_node;
    } else {
        proxy_head->next = new_node;
        proxy_head = new_node;
    }
}

void handle_client(int client_fd) {
    char buffer[BUFFER_SIZE];
    int read_size, write_size;
    proxy_data *current_proxy = proxy_head;

    while (current_proxy) {
        if (strcmp(buffer, current_proxy->host) == 0) {
            break;
        }
        current_proxy = current_proxy->next;
    }

    if (current_proxy) {
        read_size = read(client_fd, buffer, BUFFER_SIZE);
        write_size = write(current_proxy->sockfd, buffer, read_size);
    } else {
        write(client_fd, "Error: Proxy not found.", 28);
    }
}

int main() {
    int sockfd, client_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len;

    sockfd = socket(AF_INET, SOCK_STREAM, htons(8080));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    while (1) {
        client_len = sizeof(client_addr);
        client_fd = accept(sockfd, (struct sockaddr *)&client_addr, &client_len);

        handle_client(client_fd);

        close(client_fd);
    }

    return 0;
}