//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define BACKLOG 10

char *index_html = "HTTP/1.1 200 OK\r\n" \
                    "Content-Type: text/html\r\n" \
                    "Connection: close\r\n\r\n" \
                    "<html>\r\n" \
                    "<head>\r\n" \
                    "<title>Simple Web Server</title>\r\n" \
                    "</head>\r\n" \
                    "<body>\r\n" \
                    "<h1>Welcome to Simple Web Server</h1>\r\n" \
                    "</body>\r\n" \
                    "</html>";

int main() {
    int listen_socket, client_socket;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);

    listen_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (listen_socket == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(listen_socket, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_socket, BACKLOG) == -1) {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    printf("Server started on port %d\n", PORT);

    while (1) {
        client_socket = accept(listen_socket, (struct sockaddr *)&client_addr, (socklen_t*)&addrlen);

        if (client_socket == -1) {
            perror("accept");
            continue;
        }

        send(client_socket, index_html, strlen(index_html), 0);
        close(client_socket);
    }

    return 0;
}