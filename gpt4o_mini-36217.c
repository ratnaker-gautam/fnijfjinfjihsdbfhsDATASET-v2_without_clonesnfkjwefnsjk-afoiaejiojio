//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

// Function to send response
void send_response(int client_socket, const char *content) {
    char response[BUFFER_SIZE];
    sprintf(response, "HTTP/1.1 200 OK\r\n"
                     "Content-Type: text/html\r\n"
                     "Content-Length: %zu\r\n"
                     "\r\n"
                     "%s", strlen(content), content);
    send(client_socket, response, strlen(response), 0);
}

// Function to generate a simple HTML page with statistical data
const char* generate_stats_page() {
    static char page[BUFFER_SIZE];
    const char *stats_template = "<html><head><title>Simple Web Server Stats</title></head>"
                                  "<body><h1>Statistical Data</h1>"
                                  "<p>Welcome to the Simple Web Server!</p>"
                                  "<table border='1'><tr><th>Statistic</th><th>Value</th></tr>"
                                  "<tr><td>Total Requests</td><td>%d</td></tr>"
                                  "<tr><td>Average Response Time (ms)</td><td>200</td></tr>"
                                  "<tr><td>Active Connections</td><td>%d</td></tr>"
                                  "</table></body></html>";
    static int total_requests = 0;
    total_requests++;
    
    // Simulate active connections (for demonstration purposes)
    int active_connections = rand() % 10 + 1;  // Random active connections between 1 and 10
    sprintf(page, stats_template, total_requests, active_connections);
    
    return page;
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);
    char buffer[BUFFER_SIZE];

    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Error creating socket");
        return EXIT_FAILURE;
    }

    // Bind socket to the port
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Error binding socket");
        return EXIT_FAILURE;
    }

    // Listen for incoming connections
    listen(server_socket, 5);
    printf("Server running on http://localhost:%d\n", PORT);

    // Main loop to accept requests
    while (1) {
        // Accept a connection
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Error accepting connection");
            continue;
        }

        // Read request
        memset(buffer, 0, BUFFER_SIZE);
        read(client_socket, buffer, BUFFER_SIZE - 1);
        printf("Received request:\n%s\n", buffer);

        // Generate and send response
        const char *content = generate_stats_page();
        send_response(client_socket, content);

        // Close the client socket
        close(client_socket);
    }

    // Close the server socket (unreachable code but good practice)
    close(server_socket);
    return 0;
}