//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define MAX_NODES 10
#define BUFFER_SIZE 1024

typedef struct {
    int id;
    int sockfd;
    struct sockaddr_in addr;
} Node;

Node nodes[MAX_NODES];
int node_count = 0;
pthread_mutex_t mutex;

void* listen_for_connections(void* arg) {
    Node* node = (Node*)arg;
    char buffer[BUFFER_SIZE];

    while (1) {
        int len = recv(node->sockfd, buffer, BUFFER_SIZE, 0);
        if (len > 0) {
            buffer[len] = '\0';
            printf("Node %d received: %s\n", node->id, buffer);
        }
    }
    return NULL;
}

void* create_node(void* arg) {
    Node* node = (Node*) arg;
    node->sockfd = socket(AF_INET, SOCK_DGRAM, 0);
    if (node->sockfd < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }

    bind(node->sockfd, (struct sockaddr*)&node->addr, sizeof(node->addr));

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, listen_for_connections, (void*)node);
    
    pthread_join(thread_id, NULL);
    return NULL;
}

void broadcast_message(Node* sender, const char* message) {
    pthread_mutex_lock(&mutex);
    for (int i = 0; i < node_count; i++) {
        if (nodes[i].id != sender->id) {
            sendto(sender->sockfd, message, strlen(message), 0, (struct sockaddr*)&nodes[i].addr, sizeof(nodes[i].addr));
        }
    }
    pthread_mutex_unlock(&mutex);
}

int main() {
    pthread_mutex_init(&mutex, NULL);
    
    for (int i = 0; i < MAX_NODES; i++) {
        nodes[i].id = i;
        memset(&nodes[i].addr, 0, sizeof(nodes[i].addr));
        nodes[i].addr.sin_family = AF_INET;
        nodes[i].addr.sin_addr.s_addr = INADDR_ANY;
        nodes[i].addr.sin_port = htons(PORT + i);
        
        pthread_t thread_id;
        pthread_create(&thread_id, NULL, create_node, (void*)&nodes[i]);
        
        node_count++;
        sleep(1); // Slight delay to allow for binding
    }

    char input[BUFFER_SIZE];
    while (1) {
        printf("Enter message to broadcast: ");
        fgets(input, sizeof(input), stdin);
        input[strcspn(input, "\n")] = 0; // Remove newline character

        for (int i = 0; i < node_count; i++) {
            broadcast_message(&nodes[i], input);
        }
    }

    pthread_mutex_destroy(&mutex);
    return 0;
}