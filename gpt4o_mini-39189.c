//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_NODES 100
#define MAX_NAME_LENGTH 50
#define BUFFER_SIZE 256
#define PORT 8080

typedef struct Node {
    char name[MAX_NAME_LENGTH];
    char ip[INET_ADDRSTRLEN];
    struct Node* next;
} Node;

Node* head = NULL;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void addNode(const char* name, const char* ip) {
    pthread_mutex_lock(&mutex);
    Node* newNode = (Node*)malloc(sizeof(Node));
    strcpy(newNode->name, name);
    strcpy(newNode->ip, ip);
    newNode->next = head;
    head = newNode;
    pthread_mutex_unlock(&mutex);
}

void printTopology() {
    pthread_mutex_lock(&mutex);
    Node* current = head;
    printf("Network Topology:\n");
    while (current != NULL) {
        printf("Node: %s, IP: %s\n", current->name, current->ip);
        current = current->next;
    }
    pthread_mutex_unlock(&mutex);
}

void* listenForNewNodes(void* arg) {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];

    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }
    
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address,
                                   (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            continue;
        }
        
        memset(buffer, 0, BUFFER_SIZE);
        read(new_socket, buffer, BUFFER_SIZE);
        char* name = strtok(buffer, "|");
        char* ip = strtok(NULL, "|");
        
        if (name && ip) {
            printf("Received new node: %s with IP: %s\n", name, ip);
            addNode(name, ip);
        }
        close(new_socket);
    }
    
    return NULL;
}

void cleanup() {
    Node* current = head;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }
}

int main() {
    pthread_t listenerThread;
    if (pthread_create(&listenerThread, NULL, listenForNewNodes, NULL) != 0) {
        perror("Failed to create listener thread");
        return EXIT_FAILURE;
    }

    char command[BUFFER_SIZE];
    while (1) {
        printf("Enter 'show' to display network topology or 'exit' to quit: ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline character
        
        if (strcmp(command, "show") == 0) {
            printTopology();
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            printf("Unknown command. Please try again.\n");
        }
    }
    
    pthread_cancel(listenerThread);
    pthread_join(listenerThread, NULL);
    cleanup();
    return 0;
}