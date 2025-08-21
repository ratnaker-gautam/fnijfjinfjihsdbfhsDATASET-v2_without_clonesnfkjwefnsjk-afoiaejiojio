//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUFFER_SIZE];

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        printf("socket failed\n");
        exit(EXIT_FAILURE);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("bind failed\n");
        exit(EXIT_FAILURE);
    }

    if (listen(listen_fd, 5) == -1) {
        printf("listen failed\n");
        exit(EXIT_FAILURE);
    }

    printf("Web server started on port %d\n", PORT);

    while (1) {
        socklen_t addr_size = sizeof(client_addr);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addr_size);
        if (conn_fd == -1) {
            printf("accept failed\n");
            continue;
        }

        char http_response[4096];
        snprintf(http_response, 4096, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nConnection: close\r\n\r\n"
                                         "<html>\r\n<head>\r\n<title>Welcome to the Simple Web Server</title>\r\n</head>\r\n"
                                         "<body>\r\n<h1>Welcome to the Simple Web Server</h1>\r\n"
                                         "<p>This is a simple web server written in C.</p>\r\n"
                                         "</body>\r\n</html>");

        send(conn_fd, http_response, strlen(http_response), 0);
        close(conn_fd);
    }

    return 0;
}