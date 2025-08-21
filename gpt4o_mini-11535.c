//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void love_response(int new_socket) {
    char *response_template = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/html\r\n"
        "Connection: close\r\n"
        "\r\n"
        "<html>\n"
        "  <head>\n"
        "    <title>The Blossoms of Love</title>\n"
        "  </head>\n"
        "  <body style='font-family: Arial, sans-serif; color: darkred;'>\n"
        "    <h1>Welcome to the Garden of Romance!</h1>\n"
        "    <p>Here, every request blossoms into a response. Just like love, it unfolds into beauty.</p>\n"
        "    <p>As the sun sets over our hearts, we cherish the moments we've built.</p>\n"
        "    <p>What brings you here, dear traveler of the digital realm?</p>\n"
        "    <form action='' method='GET'>\n"
        "      <input type='text' name='message' placeholder='Write a sweet nothings...'>\n"
        "      <input type='submit' value='Send Love'>\n"
        "    </form>\n"
        "  </body>\n"
        "</html>";

    write(new_socket, response_template, strlen(response_template));
}

void embrace_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }
    
    printf("Listening for love stories on port %d...\n", PORT);
    
    while (1) {
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        char buffer[BUFFER_SIZE] = {0};
        read(new_socket, buffer, BUFFER_SIZE);
        
        printf("Received a request: \n%s\n", buffer);
        
        love_response(new_socket);
        
        close(new_socket);
        printf("A lovely response has been sent, and our hearts grow fonder.\n");
    }
}

int main() {
    embrace_server();
    return 0;
}