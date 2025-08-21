//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define MAX_DEVICES 100
#define BUFFER_SIZE 256
#define PORT 8080

typedef struct {
    char name[50];
    char ip[50];
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

void* device_mapping(void* args) {
    char* ip_address = (char*)args;
    int sock;
    struct sockaddr_in server_addr;
    char message[BUFFER_SIZE];

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Socket creation error");
        return NULL;
    }

    // Specify server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, ip_address, &server_addr.sin_addr);

    // Connect to server
    if (connect(sock, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Connection Failed");
        close(sock);
        return NULL;
    }

    // Register device
    snprintf(message, sizeof(message), "Device %s at %s", "DeviceName", ip_address);
    send(sock, message, strlen(message), 0);

    close(sock);
    return NULL;
}

void* server_handler(void* arg) {
    int server_fd, new_socket, valread;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[BUFFER_SIZE];
    
    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Forcefully attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Define server address
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding
    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }

    // Listening for connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }

    printf("Server listening on port %d...\n", PORT);

    // Accepting connections and receiving messages
    while ((new_socket = accept(server_fd, (struct sockaddr*)&address, (socklen_t*)&addrlen))) {
        valread = read(new_socket, buffer, BUFFER_SIZE);
        if (valread > 0) {
            buffer[valread] = '\0';
            strcpy(devices[device_count].name, "DeviceName");
            strcpy(devices[device_count].ip, buffer + 12); // Extracting IP from the message
            device_count++;
            printf("Registered: %s\n", buffer);
            send(new_socket, "Registration successful", 22, 0);
        }
        close(new_socket);
    }

    return NULL;
}

int main(int argc, char const *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <ip_address>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    pthread_t server_thread;
    
    // Start the server in one thread
    pthread_create(&server_thread, NULL, server_handler, NULL);

    // Start the device mapper in another thread
    device_mapping((void*)argv[1]);

    // Wait for the server thread to terminate
    pthread_join(server_thread, NULL);

    // Print registered devices
    printf("Registered devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf("%s: %s\n", devices[i].name, devices[i].ip);
    }

    return 0;
}