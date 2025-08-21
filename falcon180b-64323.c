//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define MAX_CLIENTS 10
#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int server_socket = socket(AF_INET, SOCK_STREAM, 0);
    struct sockaddr_in server_addr;
    int opt = 1;
    setsockopt(server_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(8080);

    bind(server_socket, (struct sockaddr *)&server_addr, sizeof(server_addr));
    listen(server_socket, MAX_CLIENTS);

    printf("Server started on port 8080\n");

    while (1) {
        int client_socket = accept(server_socket, NULL, NULL);
        if (client_socket < 0) {
            printf("Error accepting connection\n");
            continue;
        }

        if (MAX_CLIENTS <= 0) {
            close(client_socket);
            printf("No more clients allowed\n");
            continue;
        }

        char client_ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &((struct sockaddr_in*)&server_addr)->sin_addr, client_ip, INET_ADDRSTRLEN);
        printf("Client connected: %s:%d\n", client_ip, ntohs(((struct sockaddr_in*)&server_addr)->sin_port));

        int opt = 1;
        setsockopt(client_socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

        char buffer[BUFFER_SIZE];
        while (1) {
            memset(buffer, 0, BUFFER_SIZE);
            int bytes_received = recv(client_socket, buffer, BUFFER_SIZE, 0);
            if (bytes_received <= 0) {
                printf("Client disconnected\n");
                close(client_socket);
                break;
            }

            printf("Received request: %s\n", buffer);

            if (strstr(buffer, "GET")!= NULL) {
                char* file_name = strtok(buffer, " ");
                FILE* file = fopen(file_name, "r");
                if (file == NULL) {
                    send(client_socket, "404 Not Found", strlen("404 Not Found"), 0);
                } else {
                    char content[BUFFER_SIZE];
                    fread(content, sizeof(char), BUFFER_SIZE, file);
                    send(client_socket, content, strlen(content), 0);
                    fclose(file);
                }
            } else {
                send(client_socket, "400 Bad Request", strlen("400 Bad Request"), 0);
            }
        }
    }

    close(server_socket);
    return 0;
}