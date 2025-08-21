//GPT-4o-mini DATASET v1.0 Category: Client Server Application ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <netinet/in.h>
#include <math.h>

#define PORT 8080
#define MAX_BUFFER 256

// Function to calculate area based on shape type
float calculate_area(const char* shape, float dimension) {
    if (strcmp(shape, "circle") == 0) {
        return M_PI * dimension * dimension;
    } else if (strcmp(shape, "square") == 0) {
        return dimension * dimension;
    } else if (strcmp(shape, "triangle") == 0) {
        return (sqrt(3)/4) * dimension * dimension;
    }
    return -1; // Invalid shape
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    char buffer[MAX_BUFFER] = {0};
    
    // Creating socket file descriptor
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    // Attaching socket to the port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }
    
    address.sin_family = AF_INET; // IPv4
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    // Binding the socket
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed");
        exit(EXIT_FAILURE);
    }
    
    // Listening for incoming connections
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Server is running on port %d...\n", PORT);
    
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accepting connection failed");
            exit(EXIT_FAILURE);
        }
        
        read(new_socket, buffer, MAX_BUFFER);
        printf("Received request: %s\n", buffer);

        char shape[100];
        float dimension;
        sscanf(buffer, "%s %f", shape, &dimension);
        
        float area = calculate_area(shape, dimension);
        if (area >= 0) {
            sprintf(buffer, "Area of the %s: %.2f", shape, area);
        } else {
            sprintf(buffer, "Error: Invalid shape '%s'", shape);
        }
        
        send(new_socket, buffer, strlen(buffer), 0);
        close(new_socket);
    }
    
    return 0;
}