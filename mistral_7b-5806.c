//MISTRAL-7B DATASET v1.0 Category: Building a HTTP Client ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define BUFFER_SIZE 1024

typedef struct {
    int sockfd;
    struct sockaddr_in serv_addr;
} client;

void die(const char *msg) {
    perror(msg);
    exit(1);
}

client create_client(int port, const char *host) {
    client c;

    memset(&c.serv_addr, 0, sizeof(c.serv_addr));
    c.serv_addr.sin_family = AF_INET;
    c.serv_addr.sin_port = htons(port);

    if (inet_pton(AF_INET, host, &c.serv_addr.sin_addr) <= 0)
        die("Invalid address/ Address not supported");

    if ((c.sockfd = socket(AF_INET, SOCK_STREAM, 0)) < 0)
        die("Could not create socket");

    if (connect(c.sockfd, (struct sockaddr *)&c.serv_addr, sizeof(c.serv_addr)) < 0)
        die("Connection Failed");

    return c;
}

int send_request(client *c, const char *request) {
    int num_bytes;

    if ((num_bytes = send(c->sockfd, request, strlen(request), 0)) < 0)
        die("Error sending request");

    return num_bytes;
}

void read_response(client *c, char *buffer, int size) {
    int num_bytes;

    while ((num_bytes = recv(c->sockfd, buffer, size, 0)) > 0) {
        printf("%s", buffer);
        memset(buffer, 0, size);
        fflush(stdout);
    }

    if (num_bytes < 0)
        die("Error reading response");
}

int main() {
    client c = create_client(80, "www.example.com");
    char request[BUFFER_SIZE] = "GET / HTTP/1.1\r\nHost: www.example.com\r\nAccept: text/html,application/xhtml+xml,application/xml;q=0.9,*/*;q=0.8\r\nUser-Agent: Ada Lovelace's HTTP Client/1.0\r\nConnection: keep-alive\r\n\r\n";

    if (send_request(&c, request) < 0)
        die("Error sending request");

    char buffer[BUFFER_SIZE];
    read_response(&c, buffer, BUFFER_SIZE);

    close(c.sockfd);
    return 0;
}