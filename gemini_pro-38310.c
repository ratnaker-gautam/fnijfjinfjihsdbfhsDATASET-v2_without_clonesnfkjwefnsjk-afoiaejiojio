//GEMINI-pro DATASET v1.0 Category: Socket programming ; Style: random
// A non-standard, yet expressive and powerful C Socket programming example

#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>

typedef struct {
    int fd;
    struct sockaddr_in addr;
} sock_t;

sock_t sock_new(int port, char *host) {
    sock_t sock;
    sock.fd = socket(AF_INET, SOCK_STREAM, 0);
    sock.addr.sin_family = AF_INET;
    sock.addr.sin_addr.s_addr = inet_addr(host);
    sock.addr.sin_port = htons(port);
    return sock;
}

void sock_close(sock_t *sock) {
    close(sock->fd);
}

int sock_send(sock_t *sock, char *msg, size_t len) {
    return send(sock->fd, msg, len, 0);
}

int sock_recv(sock_t *sock, char *buf, size_t len) {
    return recv(sock->fd, buf, len, 0);
}

int sock_listen(sock_t *sock) {
    return listen(sock->fd, 5);
}

sock_t sock_accept(sock_t *sock) {
    sock_t conn;
    socklen_t len = sizeof(conn.addr);
    conn.fd = accept(sock->fd, (struct sockaddr*)&conn.addr, &len);
    return conn;
}

int main() {
    sock_t server = sock_new(5000, "0.0.0.0");
    sock_listen(&server);
    sock_t client = sock_accept(&server);
    char buf[1024];
    sock_send(&client, "Greetings from server!", 23);
    sock_recv(&client, buf, 1024);
    printf("Client says: %s\n", buf);
    sock_close(&client);
    sock_close(&server);
    return 0;
}