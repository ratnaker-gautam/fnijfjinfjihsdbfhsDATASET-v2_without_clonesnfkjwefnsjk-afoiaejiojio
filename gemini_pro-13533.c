//GEMINI-pro DATASET v1.0 Category: Networking ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

#define PORT 8080

int main() {
    int s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == -1) {
        perror("socket");
        return EXIT_FAILURE;
    }

    struct sockaddr_in addr;
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(s, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
        perror("bind");
        return EXIT_FAILURE;
    }

    if (listen(s, 5) == -1) {
        perror("listen");
        return EXIT_FAILURE;
    }

    int c = accept(s, NULL, NULL);
    if (c == -1) {
        perror("accept");
        return EXIT_FAILURE;
    }

    char buf[1024];
    while (1) {
        int n = read(c, buf, 1024);
        if (n == 0) {
            break;
        } else if (n == -1) {
            perror("read");
            return EXIT_FAILURE;
        }

        write(c, buf, n);
    }

    close(c);
    close(s);
    return EXIT_SUCCESS;
}