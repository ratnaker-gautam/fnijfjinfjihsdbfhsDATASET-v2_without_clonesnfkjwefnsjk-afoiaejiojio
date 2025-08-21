//GEMINI-pro DATASET v1.0 Category: Network Topology Mapper ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX_HOP 10
#define MAX_BUFFER_SIZE 1024

struct node {
    char *ip_address;
    int hop_count;
    struct node *next;
};

struct node *head = NULL;
struct node *tail = NULL;

void add_node(char *ip_address, int hop_count) {
    struct node *new_node = malloc(sizeof(struct node));
    new_node->ip_address = malloc(strlen(ip_address) + 1);
    strcpy(new_node->ip_address, ip_address);
    new_node->hop_count = hop_count;
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
        tail = new_node;
    } else {
        tail->next = new_node;
        tail = new_node;
    }
}

void print_topology() {
    struct node *current_node = head;

    while (current_node != NULL) {
        printf("%s %d\n", current_node->ip_address, current_node->hop_count);
        current_node = current_node->next;
    }
}

void free_topology() {
    struct node *current_node = head;
    struct node *next_node;

    while (current_node != NULL) {
        next_node = current_node->next;
        free(current_node->ip_address);
        free(current_node);
        current_node = next_node;
    }

    head = NULL;
    tail = NULL;
}

int main(int argc, char **argv) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <seed IP address>\n", argv[0]);
        return EXIT_FAILURE;
    }

    char *seed_ip_address = argv[1];
    int hop_count = 0;

    add_node(seed_ip_address, hop_count);

    while (hop_count < MAX_HOP) {
        struct node *current_node = head;

        while (current_node != NULL) {
            char *ip_address = current_node->ip_address;
            int socket_fd = socket(AF_INET, SOCK_STREAM, 0);

            if (socket_fd == -1) {
                perror("socket");
                continue;
            }

            struct sockaddr_in server_address;
            memset(&server_address, 0, sizeof(server_address));
            server_address.sin_family = AF_INET;
            server_address.sin_port = htons(80);

            if (inet_pton(AF_INET, ip_address, &server_address.sin_addr) == -1) {
                perror("inet_pton");
                close(socket_fd);
                continue;
            }

            if (connect(socket_fd, (struct sockaddr *) &server_address, sizeof(server_address)) == -1) {
                perror("connect");
                close(socket_fd);
                continue;
            }

            char buffer[MAX_BUFFER_SIZE];
            int bytes_received = recv(socket_fd, buffer, MAX_BUFFER_SIZE, 0);

            if (bytes_received == -1) {
                perror("recv");
                close(socket_fd);
                continue;
            }

            char *ptr = buffer;

            while (ptr != NULL) {
                char *line = strsep(&ptr, "\n");

                if (line != NULL && strlen(line) > 0) {
                    char *ip_address = strtok(line, " ");

                    if (ip_address != NULL && strlen(ip_address) > 0) {
                        if (strcmp(ip_address, seed_ip_address) != 0) {
                            add_node(ip_address, hop_count + 1);
                        }
                    }
                }
            }

            close(socket_fd);
            current_node = current_node->next;
        }

        hop_count++;
    }

    print_topology();
    free_topology();

    return EXIT_SUCCESS;
}