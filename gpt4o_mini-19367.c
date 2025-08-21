//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

void surreal_response(int new_socket) {
    char *response_template = 
        "HTTP/1.1 200 OK\r\n"
        "Content-Type: text/plain; charset=UTF-8\r\n"
        "Content-Length: %d\r\n"
        "\r\n"
        "%s";

    const char *sheep_dreaming = 
        "As the clock ticked, shadows danced with gusto,\n"
        "In a meadow where elephants played chess atop daisies.\n"
        "Oh the flamingos, with their tropical ties,\n"
        "Gazed at the sky where the lemon trees sigh.\n";

    char formatted_response[BUFFER_SIZE];
    int len = snprintf(formatted_response, sizeof(formatted_response), 
                       sheep_dreaming, strlen(sheep_dreaming));

    if (len < 0) {
        perror("Failed to format response");
        return;
    }

    char final_response[BUFFER_SIZE];
    snprintf(final_response, sizeof(final_response), response_template, len, formatted_response);

    send(new_socket, final_response, strlen(final_response), 0);
}

void surreal_server() {
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);
    
    /* The sky turned into a painting, as the sun melted like cheese, a server shall rise */
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("Socket creation error");
        exit(EXIT_FAILURE);
    }

    /* Envelop the socket in its mother's love */
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("Set socket options error");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    /* Bind the golden thread of connection to the mystical land */
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    /* The whispering winds invited the world to connect */
    if (listen(server_fd, 3) < 0) {
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    /* The great circle opened its arms to all curious souls */
    while (1) {
        printf("Waiting for a connection in this enchanted forest...\n");

        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Accept failed");
            exit(EXIT_FAILURE);
        }

        /* A luminous moment, where dreams turn into reality */
        printf("A gentle breath has arrived...\n");
        surreal_response(new_socket);
        
        /* The dreamt world fades as a gentle floating cloud departs */
        close(new_socket);
    }
}

int main() {
    surreal_server();
    return 0; // The end of a beautiful tale
}