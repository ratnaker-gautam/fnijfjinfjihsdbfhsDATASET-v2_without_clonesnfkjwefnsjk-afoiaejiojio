//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void respond_with_html(int client_socket) {
    char *html_response = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<html>"
        "<head><title>Simple Web Server</title></head>"
        "<body>"
        "<h1>Welcome to My Simple Web Server!</h1>"
        "<p>This is a simple web server implemented in C.</p>"
        "<p>Enjoy exploring!</p>"
        "</body>"
        "</html>";
    
    send(client_socket, html_response, strlen(html_response), 0);
}

void log_request(const char *request) {
    FILE *log_file = fopen("server.log", "a");
    if (log_file != NULL) {
        fprintf(log_file, "Received Request:\n%s\n", request);
        fclose(log_file);
    }
}

int main() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addr_len = sizeof(client_addr);
    char request_buffer[BUFFER_SIZE];

    // Creating the socket
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Setting up the server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    // Binding the socket
    if (bind(server_socket, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Listening for incoming connections
    if (listen(server_socket, 5) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }
    
    printf("Simple Web Server is running on port %d...\n", PORT);

    while (1) {
        // Accepting a client connection
        client_socket = accept(server_socket, (struct sockaddr*)&client_addr, &addr_len);
        if (client_socket < 0) {
            perror("Connection failed");
            continue;
        }

        // Reading the request
        memset(request_buffer, 0, BUFFER_SIZE);
        read(client_socket, request_buffer, BUFFER_SIZE - 1);
        
        // Log the request
        log_request(request_buffer);

        // Respond with HTML
        respond_with_html(client_socket);

        // Closing the client socket
        close(client_socket);
        printf("Handled a request from a client.\n");
    }

    // Closing the server socket (unreachable code if while(1))
    close(server_socket);
    return 0;
}