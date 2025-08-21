//GPT-4o-mini DATASET v1.0 Category: Browser Plugin ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    read(client_socket, buffer, sizeof(buffer));
    
    // Prepare the response
    const char *html_response = "HTTP/1.1 200 OK\r\n"
                                "Content-Type: text/html\r\n"
                                "Connection: close\r\n\r\n"
                                "<!DOCTYPE html>"
                                "<html lang='en'>"
                                "<head><meta charset='UTF-8'><title>Simple C Web Server</title></head>"
                                "<body>"
                                "<h1>Hello from C Web Server!</h1>"
                                "<p>This is a simple web server written in C.</p>"
                                "<p>Current Time: %s</p>"
                                "</body>"
                                "</html>";
                                
    // Get current time
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    char time_string[26];
    strftime(time_string, sizeof(time_string), "%Y-%m-%d %H:%M:%S", tm_info);
    
    // Create the actual response string
    char response[BUFFER_SIZE];
    snprintf(response, sizeof(response), html_response, time_string);
    
    // Send the response
    write(client_socket, response, strlen(response));
    close(client_socket);
}

int main() {
    // Create a TCP socket
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }
    
    struct sockaddr_in server_address;
    server_address.sin_family = AF_INET;
    server_address.sin_addr.s_addr = INADDR_ANY;
    server_address.sin_port = htons(PORT);
    
    // Bind the socket to a specific IP and port
    if (bind(server_socket, (struct sockaddr *)&server_address, sizeof(server_address)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    // Start listening for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server is listening on port %d...\n", PORT);
    
    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            perror("Client accept failed");
            continue;
        }
        handle_client(client_socket);
    }
    
    // Close the server socket (this part will never be reached in this infinite loop)
    close(server_socket);
    return 0;
}