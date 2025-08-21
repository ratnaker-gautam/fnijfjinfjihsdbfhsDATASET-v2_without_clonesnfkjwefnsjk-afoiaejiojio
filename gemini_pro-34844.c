//GEMINI-pro DATASET v1.0 Category: Smart home light control ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 8080
#define IP_ADDRESS "192.168.1.1"

// Structure to store the state of a light
typedef struct {
    char name[32];
    int state; // 0 for off, 1 for on
    int brightness; // 0-255
} light_state;

// Array to store the state of all lights
light_state lights[10];

// Function to handle incoming connections
void* handle_connection(void* arg) {
    int sock = *(int*)arg;
    char buffer[1024];
    int n;

    // Receive the request from the client
    n = recv(sock, buffer, sizeof(buffer), 0);
    if (n < 0) {
        perror("recv");
        close(sock);
        return NULL;
    }

    // Parse the request
    char* request = strtok(buffer, " ");
    char* light_name = strtok(NULL, " ");
    char* action = strtok(NULL, " ");
    char* value = strtok(NULL, " ");

    // Find the light by name
    light_state* light = NULL;
    for (int i = 0; i < 10; i++) {
        if (strcmp(lights[i].name, light_name) == 0) {
            light = &lights[i];
            break;
        }
    }

    // If the light was not found, send an error response
    if (light == NULL) {
        char* error = "Error: Light not found";
        send(sock, error, strlen(error), 0);
        close(sock);
        return NULL;
    }

    // Handle the request
    if (strcmp(action, "on") == 0) {
        light->state = 1;
        send(sock, "OK", 2, 0);
    } else if (strcmp(action, "off") == 0) {
        light->state = 0;
        send(sock, "OK", 2, 0);
    } else if (strcmp(action, "brightness") == 0) {
        light->brightness = atoi(value);
        send(sock, "OK", 2, 0);
    } else {
        char* error = "Error: Invalid action";
        send(sock, error, strlen(error), 0);
        close(sock);
        return NULL;
    }

    // Close the connection
    close(sock);
    return NULL;
}

int main() {
    // Create a socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket");
        return -1;
    }

    // Set the socket options
    int opt = 1;
    setsockopt(sock, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt));

    // Bind the socket to the IP address and port
    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = inet_addr(IP_ADDRESS);
    addr.sin_port = htons(PORT);
    if (bind(sock, (struct sockaddr*)&addr, sizeof(addr)) < 0) {
        perror("bind");
        return -1;
    }

    // Listen for incoming connections
    if (listen(sock, 5) < 0) {
        perror("listen");
        return -1;
    }

    // Initialize the lights
    for (int i = 0; i < 10; i++) {
        sprintf(lights[i].name, "Light %d", i);
        lights[i].state = 0;
        lights[i].brightness = 0;
    }

    // Main loop
    while (1) {
        // Accept incoming connections
        int new_sock = accept(sock, NULL, NULL);
        if (new_sock < 0) {
            perror("accept");
            continue;
        }

        // Create a new thread to handle the connection
        pthread_t thread;
        pthread_create(&thread, NULL, handle_connection, &new_sock);
    }

    // Close the socket
    close(sock);
    return 0;
}