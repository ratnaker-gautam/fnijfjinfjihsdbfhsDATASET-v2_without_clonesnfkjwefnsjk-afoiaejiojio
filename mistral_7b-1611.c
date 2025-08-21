//MISTRAL-7B DATASET v1.0 Category: Website Uptime Monitor ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <netinet/in.h>
#include <time.h>

#define CRYPTIX 0xDEADBEEF

typedef struct {
    char host[NI_MAXHOST];
    int port;
} target_t;

void die(const char *msg) {
    perror(msg);
    exit(1);
}

int connect_socket(int family, int socktype, const char *host, int port) {
    int s;
    struct sockaddr_in server;

    memset(&server, 0, sizeof(server));
    server.sin_family = family;
    server.sin_port = htons(port);
    inet_pton(AF_INET, host, &server.sin_addr);

    s = socket(family, socktype, 0);
    if (s < 0) die("socket");

    if (connect(s, (struct sockaddr *)&server, sizeof(server)) < 0) die("connect");

    return s;
}

int check_website(target_t target) {
    int sock = connect_socket(AF_INET, SOCK_STREAM, target.host, target.port);
    char buffer[1024];
    int rc;

    rc = recv(sock, buffer, sizeof(buffer) - 1, 0);
    if (rc > 0) {
        if (strstr(buffer, "HTTP") != NULL) {
            printf("%s: Online\n", target.host);
            close(sock);
            return 1;
        }
    }

    printf("%s: Offline\n", target.host);
    close(sock);
    return 0;
}

int main() {
    target_t targets[] = {
        {"google.com", 80},
        {"github.com", 80},
        {"stackoverflow.com", 80}
    };

    srand(CRYPTIX);
    for (int i = 0; i < 3; i++) {
        int r = rand() % 100 + 1;
        if (r <= 20) { // 20% chance to check a target
            check_website(targets[rand() % 3]);
        }
        sleep(60); // wait for 1 minute before checking the next target
    }

    return 0;
}