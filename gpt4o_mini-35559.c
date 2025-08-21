//GPT-4o-mini DATASET v1.0 Category: Remote control Vehicle Simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define MAX_VEHICLES 5
#define BUFFER_SIZE 256

typedef struct {
    int id;
    char ip_address[16];
    int port;
    int position;
} Vehicle;

Vehicle vehicles[MAX_VEHICLES];
int vehicle_count = 0;
pthread_mutex_t lock;

void *vehicle_thread(void *arg) {
    Vehicle *v = (Vehicle *)arg;
    char buffer[BUFFER_SIZE];
    int sockfd;

    // Create a socket
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("Socket creation failed");
        return NULL;
    }

    struct sockaddr_in servaddr;
    servaddr.sin_family = AF_INET;
    servaddr.sin_addr.s_addr = INADDR_ANY;
    servaddr.sin_port = htons(v->port);

    // Binding the socket
    if (bind(sockfd, (const struct sockaddr *)&servaddr, sizeof(servaddr)) < 0) {
        perror("Bind failed");
        close(sockfd);
        return NULL;
    }

    while (1) {
        int len = sizeof(servaddr);
        int n = recvfrom(sockfd, buffer, BUFFER_SIZE, MSG_WAITALL, (struct sockaddr *)&servaddr, &len);
        buffer[n] = '\0';

        // Process command
        pthread_mutex_lock(&lock);
        if (strcmp(buffer, "FORWARD") == 0) {
            v->position += 1;
            printf("Vehicle %d moved forward to position %d\n", v->id, v->position);
        } else if (strcmp(buffer, "BACKWARD") == 0) {
            v->position -= 1;
            printf("Vehicle %d moved backward to position %d\n", v->id, v->position);
        } else if (strcmp(buffer, "STATUS") == 0) {
            printf("Vehicle %d is at position %d\n", v->id, v->position);
        }
        pthread_mutex_unlock(&lock);
    }

    close(sockfd);
    return NULL;
}

void broadcast_command(const char *command) {
    int sockfd;
    struct sockaddr_in servaddr;
    
    if ((sockfd = socket(AF_INET, SOCK_DGRAM, 0)) < 0) {
        perror("Socket creation failed");
        return;
    }

    servaddr.sin_family = AF_INET;
    servaddr.sin_port = htons(PORT);
    servaddr.sin_addr.s_addr = INADDR_BROADCAST;

    sendto(sockfd, command, strlen(command), MSG_CONFIRM, (const struct sockaddr *)&servaddr, sizeof(servaddr));
    printf("Broadcasted command: %s\n", command);
    
    close(sockfd);
}

int main() {
    pthread_mutex_init(&lock, NULL);
    
    // Initialize vehicles
    for (int i = 0; i < MAX_VEHICLES; i++) {
        vehicles[i].id = i + 1;
        strcpy(vehicles[i].ip_address, "127.0.0.1");
        vehicles[i].port = PORT + i;
        vehicles[i].position = 0;

        pthread_t tid;
        pthread_create(&tid, NULL, vehicle_thread, (void *)&vehicles[i]);
    }

    while (1) {
        char command[BUFFER_SIZE];
        printf("Enter command (FORWARD, BACKWARD, STATUS, or EXIT): ");
        fgets(command, BUFFER_SIZE, stdin);
        command[strcspn(command, "\n")] = 0;  // Remove the newline character

        if (strcmp(command, "EXIT") == 0) {
            break;
        }
        
        broadcast_command(command);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}