//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h> 
#include <sys/types.h> 
#include <sys/socket.h> 
#include <netinet/in.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 2048

void respond_to_request(int new_socket) {
    char buffer[BUFFER_SIZE] = {0};
    read(new_socket, buffer, BUFFER_SIZE);
    
    // The surrealist response—an existential canvas 
    char *response_head = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n\r\n";
    char *response_body = "<html><head><title>Surrealist Web Server</title></head>"
                          "<body><h1>Welcome to the Landscape of Dreams</h1>"
                          "<p>The server is alive, a floating cloud of thoughts, whispering the echoes of forgotten memories.</p>"
                          "<p>Randomness serves as the architect of chaos, as the clock ticks backwards.</p>"
                          "<p>Behold! A fractal universe where reality dissolves into the void.</p>"
                          "<p>Time is but a gentle breeze, and the server wakes from its slumber to share its tales.</p>"
                          "<p>Request: <pre>%s</pre></p></body></html>";

    // Craft a message with the request
    char *full_response = malloc(strlen(response_head) + strlen(response_body) + strlen(buffer) + 1);
    sprintf(full_response, "%s" "%s", response_head, response_body);
    
    // Send the fluid response
    write(new_socket, full_response, strlen(full_response));
    free(full_response);
    close(new_socket);
}

void surreal_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // The cosmic dance of socket creation
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed, the universe shivered.");
        exit(EXIT_FAILURE);
    }
    
    // Embracing the sun, binding the ephemeral essence
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Setting socket options failed, the goblins laughed.");
        exit(EXIT_FAILURE);
    }

    // Prepare the eternal data and fill the magical ether
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);
    
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Binding failed, a dream shattered.");
        exit(EXIT_FAILURE);
    }

    // Congratulating the void, listening for whispers
    if (listen(server_fd, 3) < 0) {
        perror("Listening failed, silence ruled the day.");
        exit(EXIT_FAILURE);
    }

    // A loop to catch the drifting souls
    while (1) {
        printf("The server dreams upon port %d...\n", PORT);
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accepting connection failed, lucidity lost.");
            exit(EXIT_FAILURE);
        }
        // Call forth the essence of the request
        respond_to_request(new_socket);
    }
}

int main() {
    surreal_server();
    return 0;
}