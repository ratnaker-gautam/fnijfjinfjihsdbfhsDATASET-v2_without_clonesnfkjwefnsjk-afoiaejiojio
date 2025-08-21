//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUF_SIZE 1024

// Prototypes of functions to handle love and requests
void listen_to_the_heavens(int server_fd);
void respond_to_love(int new_socket);
void say_goodbye(int new_socket);

int main() {
    // The tale begins...
    int server_fd, new_socket;
    struct sockaddr_in address;
    int opt = 1;
    int addrlen = sizeof(address);

    // Setting the stage for our noble server
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0) {
        perror("A tragedy in the making: socket creation failed");
        exit(EXIT_FAILURE);
    }

    // Binding the love to the chosen port
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        perror("A clash betwixt love and duty: setsockopt failed");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    // Binding the server to the heart of Verona
    if (bind(server_fd, (struct sockaddr *)&address, sizeof(address)) < 0) {
        perror("The hands of fate, a binding undone");
        exit(EXIT_FAILURE);
    }

    // Listening for visitors to our court
    if (listen(server_fd, 3) < 0) {
        perror("The hearts of many, left unheeded");
        exit(EXIT_FAILURE);
    }

    printf("A web server stands, waiting in Verona at port %d...\n", PORT);

    // Let the stories unfold
    while (1) {
        // A new soul approaches
        if ((new_socket = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("Oh cruel fate, a connection denied!");
            exit(EXIT_FAILURE);
        }

        listen_to_the_heavens(new_socket);
    }

    return 0;
}

// Hear the voice of the asking soul
void listen_to_the_heavens(int server_fd) {
    char buffer[BUF_SIZE] = {0};
    read(server_fd, buffer, BUF_SIZE);

    printf("A call from the heart: %s\n", buffer);
    
    // Respond to tender hearts, like Romeo to Juliet
    respond_to_love(server_fd);
}

// Respond as love does: passionately!
void respond_to_love(int new_socket) {
    // A simple love letter in return
    const char *response = "HTTP/1.1 200 OK\r\n"
                           "Content-Type: text/html\r\n"
                           "Content-Length: 74\r\n"
                           "\r\n"
                           "<html><body><h1>Oh sweet Juliet!</h1>"
                           "<p>Our love conquers all!</p></body></html>";

    send(new_socket, response, strlen(response), 0);
    printf("A reply was sent to the beloved...\n");

    // Love cannot linger forever; a farewell awaits
    say_goodbye(new_socket);
}

// Bid farewell to the departing
void say_goodbye(int new_socket) {
    close(new_socket);
    printf("The bond of connection has been severed, but love remains...\n");
}