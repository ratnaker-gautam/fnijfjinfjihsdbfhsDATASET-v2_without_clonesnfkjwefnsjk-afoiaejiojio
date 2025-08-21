//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 10
#define BUFSIZE 1024

// Function to craft a poetic love letter response
const char* love_letter() {
    return "HTTP/1.1 200 OK\r\n"
           "Content-Type: text/html\r\n"
           "Connection: close\r\n\r\n"
           "<html>\n"
           "<head><title>A Love Letter</title></head>\n"
           "<body>\n"
           "<h1>To My Dearest</h1>\n"
           "<p>In the realm of algorithm and syntax,</p>\n"
           "<p>Our hearts entwine like intertwined lines of code.</p>\n"
           "<p>As bytes flow through the vast expanse of the internet,</p>\n"
           "<p>Your love compiles my very existence.</p>\n"
           "<p>Each request made, reminds me of our sweet moments together.</p>\n"
           "<p>To be with you is to execute joy endlessly.</p>\n"
           "<footer><p>Forever in love,<br>The C Programmer</p></footer>\n"
           "</body>\n"
           "</html>\n";
}

int main() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    // Create a listening socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    // Set socket options
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    // Bind the socket to the specified port
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Listen for incoming connections
    if (listen(server_fd, BACKLOG) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    printf("A romantic server is waiting for your connection on port %d...\n", PORT);

    // Accept incoming connections and respond with love
    while (1) {
        // Accept a new connection
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        // Buffer to store the incoming request
        char buffer[BUFSIZE] = {0};
        read(new_socket, buffer, BUFSIZE);

        printf("Received request:\n%s\n", buffer);

        // Send the love letter as a response
        const char *response = love_letter();
        write(new_socket, response, strlen(response));

        // Close the socket after sending the response
        close(new_socket);
        printf("A love letter has been sent. Awaiting the next connection...\n");
    }

    // Close the main socket
    close(server_fd);
    return 0;
}