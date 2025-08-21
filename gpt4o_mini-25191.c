//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <time.h>

#define PORT 8080
#define BUFFER_SIZE 2048
#define FILE_PATH "limitless_forgotten_dream.html"

void surreal_response(int client_socket) {
    char *surreal_http_header = "HTTP/1.1 200 OK\r\n"
                                "Content-Type: text/html; charset=UTF-8\r\n"
                                "Connection: close\r\n\r\n";

    char *surreal_body =
        "<html lang='en'>"
        "<head><title>Unfathomable Realms</title></head>"
        "<body style='background-color:black;color:whitesmoke;'>"
        "<h1>The Liminal Spaces of Existence</h1>"
        "<p>Welcome to the web of dreams that dance at the edge of shadows.</p>"
        "<p>Once a gust of wind carried the echoes of forgotten memories.</p>"
        "<p>The sky rains colors that never existed, while the mountains float like thoughts.</p>"
        "<p>Click here if you dare to sail among the clouds: <a href='#' onclick='alert(\"Dreams can fly, but only the brave can soar!\")'>Soar!</a></p>"
        "<footer><p>&copy; Surreal Devs - Embrace the Dreamstate</p></footer>"
        "</body>"
        "</html>";

    send(client_socket, surreal_http_header, strlen(surreal_http_header), 0);
    send(client_socket, surreal_body, strlen(surreal_body), 0);
}

void handle_client(int client_socket) {
    char buffer[BUFFER_SIZE];
    int read_size = read(client_socket, buffer, BUFFER_SIZE - 1);
    
    if (read_size < 0) {
        perror("Error reading from client");
        close(client_socket);
        return;
    }

    buffer[read_size] = '\0'; // Null-terminate the buffer

    if (strstr(buffer, "GET / ")) {
        surreal_response(client_socket);
    } else {
        // If the request is not understood, we respond with a surreal message
        char *not_found_http_header = "HTTP/1.1 404 Not Found\r\n"
                                      "Content-Type: text/html; charset=UTF-8\r\n"
                                      "Connection: close\r\n\r\n";

        char *not_found_body = 
            "<html><head><title>404 Not Found</title></head>"
            "<body><h1>Lost in the void...</h1>"
            "<p>Where did your request wander?</p>"
            "<p>Perhaps you meant to meet the essence of existence?</p>"
            "<footer>&copy; Surreal Devs - Glimpses of Abstractions</footer>"
            "</body></html>";

        send(client_socket, not_found_http_header, strlen(not_found_http_header), 0);
        send(client_socket, not_found_body, strlen(not_found_body), 0);
    }

    // Closing the socket softly, like a whisper fading into the night
    close(client_socket);
}

int create_server() {
    int server_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    socklen_t client_addr_len = sizeof(client_addr);

    // Like a clock that ticks in reverse, we create the server
    server_socket = socket(AF_INET, SOCK_STREAM, 0);
    if (server_socket < 0) {
        perror("Could not create socket");
        exit(EXIT_FAILURE);
    }

    // In the kaleidoscope of configurations, we set the address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET; 
    server_addr.sin_addr.s_addr = INADDR_ANY; 
    server_addr.sin_port = htons(PORT); 

    // Binding the ephemeral whispers of data to an ephemeral realm
    if (bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("Bind failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    // Waiting for souls to traverse the labyrinth of ones and zeroes
    if (listen(server_socket, 3) < 0) {
        perror("Listen failed");
        close(server_socket);
        exit(EXIT_FAILURE);
    }

    printf("Server running on http://127.0.0.1:%d/\n", PORT);
    while (1) {
        // The opening of an unforeseen curtain, revealing another performance
        client_socket = accept(server_socket, (struct sockaddr *)&client_addr, &client_addr_len);
        if (client_socket < 0) {
            perror("Accept failed");
            continue;
        }
        
        // A new thread woven into the tapestry of time
        handle_client(client_socket);
    }

    return 0;
}

int main() {
    // The dream forges the surreal server
    create_server();

    return 0; // Even in the surreal, we must return to the grounding of existence
}