//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024
#define MAX_CONNECTIONS 10

void handle_request(int client_socket) {
    char buffer[BUFFER_SIZE];
    read(client_socket, buffer, sizeof(buffer) - 1);
    
    // Log the HTTP request
    printf("Received request:\n%s\n", buffer);
    
    // Basic HTTP response
    char *http_response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n\r\n"
        "<html><body>"
        "<h1>Welcome to the Statistical Web Server!</h1>"
        "<p>This server provides statistical information.</p>"
        "<form action=\"/stats\" method=\"GET\">"
        "<input type=\"number\" name=\"num\" placeholder=\"Enter a number\">"
        "<input type=\"submit\" value=\"Submit\">"
        "</form>"
        "</body></html>";
    
    // Send the response to the client
    write(client_socket, http_response, strlen(http_response));
    close(client_socket);
}

void serve_static_page(int client_socket) {
    char *response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n\r\n"
        "<html><body>"
        "<h1>Statistics Service</h1>"
        "<p>Use the form to submit a number for statistical analysis.</p>"
        "</body></html>";
    
    write(client_socket, response, strlen(response));
    close(client_socket);
}

void calculate_statistics(int client_socket, int number) {
    double mean, variance;
    int count = 1;

    // In a real application you would likely gather data from a database or a shared structure,
    // Here we are using the number directly for demonstration purposes
    mean = number; // Simple mean since we only have one number as part of the calculation
    variance = 0.0; // Variance is 0 for a single value
    
    char stats_response[BUFFER_SIZE];
    snprintf(stats_response, sizeof(stats_response),
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n\r\n"
        "<html><body>"
        "<h1>Statistics Result</h1>"
        "<p>Number: %d</p>"
        "<p>Mean: %.2f</p>"
        "<p>Variance: %.2f</p>"
        "<br><a href=\"/\">Back to Home</a>"
        "</body></html>", number, mean, variance);
    
    write(client_socket, stats_response, strlen(stats_response));
    close(client_socket);
}

void parse_request(char *request, int client_socket) {
    if (strstr(request, "GET /stats?num=") != NULL) {
        char *num_str = strstr(request, "num=") + 4;
        int number = atoi(num_str); // Extract number and convert to integer
        calculate_statistics(client_socket, number);
    } else if (strstr(request, "GET /") != NULL) {
        serve_static_page(client_socket);
    } else {
        char *not_found_response = 
            "HTTP/1.1 404 Not Found\r\n"
            "Content-Type: text/html\r\n"
            "Connection: close\r\n\r\n"
            "<html><body>"
            "<h1>Error 404: Not Found</h1>"
            "</body></html>";
        
        write(client_socket, not_found_response, strlen(not_found_response));
        close(client_socket);
    }
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_address, client_address;
    socklen_t client_length = sizeof(client_address);
    
    // Create socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Unable to create socket");
        exit(EXIT_FAILURE);
    }

    // Prepare the sockaddr_in structure
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);

    // Bind the socket
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Binding failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Listen for incoming connections
    listen(server_socket, MAX_CONNECTIONS);
    printf("Server is listening on port %d\n", PORT);
    
    while (1) {
        // Accept incoming connections
        client_socket = accept(server_socket, (struct sockaddr *)&client_address, &client_length);
        if (client_socket < 0) {
            perror("Failed to accept connection");
            continue;
        }
        
        handle_request(client_socket);
    }

    // Close server socket
    close(server_socket);
    return 0;
}