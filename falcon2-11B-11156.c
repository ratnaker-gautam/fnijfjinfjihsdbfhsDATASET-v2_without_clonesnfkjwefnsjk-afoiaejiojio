//Falcon2-11B DATASET v1.0 Category: Simple HTTP Proxy ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netdb.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/socket.h>
#include <errno.h>

#define SERVER_PORT 8080
#define MAX_BUFF_SIZE 1024

int main(int argc, char *argv[]) {
    int server_fd, client_fd, portno;
    struct sockaddr_in server_addr, client_addr;
    char buffer[MAX_BUFF_SIZE];
    int n;

    if (argc!= 2) {
        printf("Usage: %s <hostname>\n", argv[0]);
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(SERVER_PORT);

    if ((inet_pton(AF_INET, argv[1], &(server_addr.sin_addr)) <= 0) ||
        (portno = socket(AF_INET, SOCK_STREAM, 0)) < 0 ||
        (bind(portno, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) ||
        (listen(portno, 5) < 0)) {
        perror("listen");
        exit(1);
    }

    while (1) {
        client_fd = accept(portno, (struct sockaddr *)&client_addr, (socklen_t*)&portno);
        if (client_fd < 0) {
            perror("accept");
            exit(1);
        }

        printf("Connection from %s:%d\n", inet_ntoa(client_addr.sin_addr), ntohs(client_addr.sin_port));

        while ((n = recv(client_fd, buffer, MAX_BUFF_SIZE - 1, 0)) > 0) {
            printf("Client message: %s\n", buffer);
            if (strstr(buffer, "GET / HTTP/1.1")!= NULL) {
                char target_host[MAX_BUFF_SIZE];
                char target_path[MAX_BUFF_SIZE];
                char target_protocol[MAX_BUFF_SIZE];
                char target_version[MAX_BUFF_SIZE];
                char target_method[MAX_BUFF_SIZE];
                char target_url[MAX_BUFF_SIZE];
                char target_request_line[MAX_BUFF_SIZE];
                char target_headers[MAX_BUFF_SIZE];
                char target_body[MAX_BUFF_SIZE];

                strncpy(target_host, &(buffer[7]), MAX_BUFF_SIZE);
                strncpy(target_path, &(buffer[7 + strlen(target_host) + 1]), MAX_BUFF_SIZE);
                strncpy(target_protocol, &(buffer[7 + strlen(target_host) + 1 + strlen(target_path)]), MAX_BUFF_SIZE);
                strncpy(target_version, &(buffer[7 + strlen(target_host) + 1 + strlen(target_path) + strlen(target_protocol)]), MAX_BUFF_SIZE);
                strncpy(target_method, &(buffer[7 + strlen(target_host) + 1 + strlen(target_path) + strlen(target_protocol) + strlen(target_version)]), MAX_BUFF_SIZE);
                strncpy(target_url, &(buffer[7 + strlen(target_host) + 1 + strlen(target_path) + strlen(target_protocol) + strlen(target_version) + strlen(target_method)]), MAX_BUFF_SIZE);
                strncpy(target_request_line, &(buffer[7 + strlen(target_host) + 1 + strlen(target_path) + strlen(target_protocol) + strlen(target_version) + strlen(target_method) + strlen(target_url)]), MAX_BUFF_SIZE);
                strncpy(target_headers, &(buffer[7 + strlen(target_host) + 1 + strlen(target_path) + strlen(target_protocol) + strlen(target_version) + strlen(target_method) + strlen(target_url) + strlen(target_request_line)]), MAX_BUFF_SIZE);
                strncpy(target_body, &(buffer[7 + strlen(target_host) + 1 + strlen(target_path) + strlen(target_protocol) + strlen(target_version) + strlen(target_method) + strlen(target_url) + strlen(target_request_line) + strlen(target_headers)]), MAX_BUFF_SIZE);

                // Send request to target server
                printf("Sending request to target server %s:%s\n", target_host, target_path);
                if ((send(client_fd, target_method, strlen(target_method), 0) < 0) ||
                    (send(client_fd, target_url, strlen(target_url), 0) < 0) ||
                    (send(client_fd, target_request_line, strlen(target_request_line), 0) < 0) ||
                    (send(client_fd, target_headers, strlen(target_headers), 0) < 0) ||
                    (send(client_fd, target_body, strlen(target_body), 0) < 0)) {
                    perror("send");
                    exit(1);
                }

                // Receive response from target server
                printf("Receiving response from target server %s:%s\n", target_host, target_path);
                if ((n = recv(client_fd, buffer, MAX_BUFF_SIZE - 1, 0)) > 0) {
                    printf("Response from target server: %s\n", buffer);
                } else {
                    perror("recv");
                    exit(1);
                }
            }
        }
        close(client_fd);
    }
    return 0;
}