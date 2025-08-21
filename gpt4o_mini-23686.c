//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <pthread.h>

#define MAX_DEVICES 5
#define PORT 8080
#define BUFFER_SIZE 1024

typedef struct {
    int id;
    int socket_desc;
} Device;

Device devices[MAX_DEVICES];

void *device_function(void *arg) {
    Device *device = (Device *)arg;
    char buffer[BUFFER_SIZE];
    
    // Create socket
    device->socket_desc = socket(AF_INET, SOCK_STREAM, 0);
    if (device->socket_desc < 0) {
        perror("Socket creation failed");
        pthread_exit(NULL);
    }
    
    struct sockaddr_in server_addr;
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT + device->id);
    
    // Bind the socket
    if (bind(device->socket_desc, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(device->socket_desc);
        pthread_exit(NULL);
    }
    
    // Listen for connections
    listen(device->socket_desc, 3);
    
    printf("Device %d listening on port %d\n", device->id, PORT + device->id);
    
    while (1) {
        int new_socket;
        struct sockaddr_in client_addr;
        socklen_t addr_len = sizeof(client_addr);
        
        // Accept incoming connections
        new_socket = accept(device->socket_desc, (struct sockaddr *)&client_addr, &addr_len);
        if (new_socket < 0) {
            perror("Accept failed");
            continue;
        }

        // Receive data
        read(new_socket, buffer, BUFFER_SIZE);
        printf("Device %d received message: %s\n", device->id, buffer);
        
        // Send response
        snprintf(buffer, BUFFER_SIZE, "Device %d received your message", device->id);
        send(new_socket, buffer, strlen(buffer), 0);
        close(new_socket);
    }
}

int main() {
    pthread_t threads[MAX_DEVICES];
    
    // Create devices
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].id = i;
        pthread_create(&threads[i], NULL, device_function, (void *)&devices[i]);
    }
    
    sleep(1); // Allow devices to listen for connections
    
    // Simulate a central device that sends messages to all devices
    for (int i = 0; i < MAX_DEVICES; i++) {
        int client_socket = socket(AF_INET, SOCK_STREAM, 0);
        if (client_socket < 0) {
            perror("Socket creation failed");
            continue;
        }
        
        struct sockaddr_in server_addr;
        server_addr.sin_family = AF_INET;
        server_addr.sin_port = htons(PORT + i);
        server_addr.sin_addr.s_addr = INADDR_ANY; // In real applications, use specific IP
        
        // Connect to the device
        if (connect(client_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
            perror("Connection failed");
            close(client_socket);
            continue;
        }

        // Send a message
        char *message = "Hello from central device!";
        send(client_socket, message, strlen(message), 0);
        printf("Central device sent message to Device %d\n", i);
        
        close(client_socket);
    }
    
    // Wait for all threads to complete
    for (int i = 0; i < MAX_DEVICES; i++) {
        pthread_join(threads[i], NULL);
    }
    
    return 0;
}