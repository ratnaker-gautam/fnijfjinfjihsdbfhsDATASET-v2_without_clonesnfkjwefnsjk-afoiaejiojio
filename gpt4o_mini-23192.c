//GPT-4o-mini DATASET v1.0 Category: Simple Web Server ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#define PORT 8080
#define BACKLOG 5
#define BUFFER_SIZE 1024

const char *HTML_RESPONSE = 
"HTTP/1.1 200 OK\r\n"
"Content-Type: text/html\r\n"
"Content-Length: 129\r\n"
"\r\n"
"<html><body><h1>Welcome to the Enchanted Web Server!</h1>"
"<p>Here lies a magical realm where knights serve the most exquisite content.</p>"
"<p>Traverse the pages and bask in the glory of the online world!</p></body></html>";

void summon_socket(int *server_fd) {
    if ((*server_fd = socket(AF_INET, SOCK_STREAM, 0)) < 0) {
        perror("Knight failed to summon a socket!");
        exit(EXIT_FAILURE);
    }
}

void set_socket_options(int server_fd) {
    int opt = 1;
    if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0) {
        perror("Knight's socket option setting spell failed!");
        exit(EXIT_FAILURE);
    }
}

void bind_socket(int server_fd, struct sockaddr_in *address) {
    if (bind(server_fd, (struct sockaddr *)address, sizeof(*address)) < 0) {
        perror("Binding the mystical realm to the socket has failed!");
        exit(EXIT_FAILURE);
    }
}

void start_listening(int server_fd) {
    if (listen(server_fd, BACKLOG) < 0) {
        perror("The knights cannot listen for incoming quests!");
        exit(EXIT_FAILURE);
    }
}

void accept_requests(int server_fd) {
    int client_fd;
    struct sockaddr_in address;
    int addrlen = sizeof(address);

    while (1) {
        printf("The server is ready to accept quests (connections).\n");
        if ((client_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen)) < 0) {
            perror("The brave knight failed to accept a quest!");
            continue;
        }

        char buffer[BUFFER_SIZE] = {0};
        read(client_fd, buffer, BUFFER_SIZE);

        printf("A brave quest received: %s\n", buffer);
        
        write(client_fd, HTML_RESPONSE, strlen(HTML_RESPONSE));
        printf("The enchanted response has been delivered!\n");

        close(client_fd);
    }
}

int main() {
    int server_fd;
    struct sockaddr_in address;

    printf("In the realm of C, an enchanted web server is born!\n");

    summon_socket(&server_fd);

    set_socket_options(server_fd);

    address.sin_family = AF_INET; 
    address.sin_addr.s_addr = INADDR_ANY; 
    address.sin_port = htons(PORT); 

    bind_socket(server_fd, &address);

    start_listening(server_fd);

    accept_requests(server_fd);

    // Note: The server will run indefinitely, use Ctrl+C to exit.
    close(server_fd);
    return 0;
}