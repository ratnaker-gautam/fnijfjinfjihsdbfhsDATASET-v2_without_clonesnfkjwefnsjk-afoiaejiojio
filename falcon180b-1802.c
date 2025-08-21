//Falcon-180B DATASET v1.0 Category: Simple Web Server ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 8080
#define MAX_REQUEST_SIZE 1024
#define DOCUMENT_ROOT "./"

int main(int argc, char **argv) {
    int listen_fd, conn_fd;
    struct sockaddr_in server_addr, client_addr;
    int addrlen = sizeof(client_addr);
    char recv_buffer[MAX_REQUEST_SIZE];
    char send_buffer[MAX_REQUEST_SIZE];
    int bytes_sent;

    listen_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_fd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = htonl(INADDR_ANY);
    server_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error binding socket\n");
        exit(1);
    }

    if (listen(listen_fd, 5) == -1) {
        printf("Error listening on socket\n");
        exit(1);
    }

    printf("Server listening on port %d\n", PORT);

    while (1) {
        memset(recv_buffer, 0, MAX_REQUEST_SIZE);
        conn_fd = accept(listen_fd, (struct sockaddr *)&client_addr, &addrlen);
        if (conn_fd == -1) {
            printf("Error accepting connection\n");
            continue;
        }

        bytes_sent = recv(conn_fd, recv_buffer, MAX_REQUEST_SIZE, 0);
        if (bytes_sent == -1) {
            printf("Error receiving request\n");
            close(conn_fd);
            continue;
        }

        if (strncmp(recv_buffer, "GET /", 5)!= 0) {
            send(conn_fd, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\n\r\n", 39, 0);
            close(conn_fd);
            continue;
        }

        char *filename = recv_buffer + 5;
        int file_size = 0;
        FILE *fp = fopen(filename, "rb");
        if (fp == NULL) {
            send(conn_fd, "HTTP/1.1 404 Not Found\r\nContent-Length: 0\r\n\r\n", 39, 0);
            close(conn_fd);
            continue;
        }

        fseek(fp, 0, SEEK_END);
        file_size = ftell(fp);
        rewind(fp);

        sprintf(send_buffer, "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\nContent-Length: %d\r\n\r\n", file_size);
        send(conn_fd, send_buffer, strlen(send_buffer), 0);

        while (file_size > 0) {
            int bytes_to_send = file_size > MAX_REQUEST_SIZE? MAX_REQUEST_SIZE : file_size;
            fread(send_buffer, 1, bytes_to_send, fp);
            send(conn_fd, send_buffer, bytes_to_send, 0);
            file_size -= bytes_to_send;
        }

        fclose(fp);
        close(conn_fd);
    }

    close(listen_fd);
    return 0;
}