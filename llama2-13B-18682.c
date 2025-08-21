//LLAMA2-13B DATASET v1.0 Category: Binary search trees ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define MAX_NODES 10
#define MAX_KEY_LEN 100
#define PORT 8080

struct node {
    int key;
    struct node *left;
    struct node *right;
};

struct node *root;

void init_tree(void) {
    root = NULL;
}

int insert_node(int key) {
    struct node *new_node = (struct node *)malloc(sizeof(struct node));
    new_node->key = key;
    new_node->left = NULL;
    new_node->right = NULL;

    if (root == NULL) {
        root = new_node;
    } else {
        int compare = strcmp(root->key, key);
        if (compare < 0) {
            root->left = new_node;
        } else if (compare > 0) {
            root->right = new_node;
        } else {
            // key already exists, do nothing
            free(new_node);
            return 0;
        }
    }

    return 1;
}

int search_node(int key) {
    struct node *current = root;

    while (current != NULL) {
        int compare = strcmp(current->key, key);
        if (compare == 0) {
            return current;
        }

        if (compare < 0) {
            current = current->left;
        } else {
            current = current->right;
        }
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    int sock;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_len = sizeof(client_addr);
    char buffer[1024];

    // init tree
    init_tree();

    // start server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);
    listen(sock, 3);

    while (1) {
        // accept client connection
        accept(sock, (struct sockaddr *)&client_addr, &client_len);

        // receive key from client
        read(sock, buffer, 1024);
        int key = atoi(buffer);

        // search for key in tree
        struct node *node = search_node(key);

        // send result to client
        if (node != NULL) {
            send(sock, "Found key: ", 10, 0);
            send(sock, &node->key, sizeof(int), 0);
        } else {
            send(sock, "Key not found.", 13, 0);
        }

        close(sock);
    }

    return 0;
}