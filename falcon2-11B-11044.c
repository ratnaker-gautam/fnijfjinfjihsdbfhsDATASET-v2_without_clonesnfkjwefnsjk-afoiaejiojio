//Falcon2-11B DATASET v1.0 Category: Simple Web Server ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT 8080

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        fprintf(stderr, "Usage: %s <file>\n", argv[0]);
        exit(1);
    }

    char *file_path = argv[1];

    int server_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        exit(1);
    }

    listen(server_fd, 5);

    while (1) {
        conn_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (conn_fd == -1) {
            perror("accept");
            continue;
        }

        printf("Connection established from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        char buffer[1024];
        int read_bytes;
        while ((read_bytes = read(conn_fd, buffer, sizeof(buffer))) > 0) {
            printf("Received: %s\n", buffer);
            if (strcmp(buffer, "GET /") == 0) {
                char file_name[1024];
                strncpy(file_name, file_path, sizeof(file_name));
                file_name[sizeof(file_name) - 1] = '\0';
                printf("Sending file: %s\n", file_name);
                send(conn_fd, file_name, sizeof(file_name), 0);
            } else {
                printf("Invalid request: %s\n", buffer);
                close(conn_fd);
                break;
            }
        }

        close(conn_fd);
    }

    close(server_fd);
    return 0;
}