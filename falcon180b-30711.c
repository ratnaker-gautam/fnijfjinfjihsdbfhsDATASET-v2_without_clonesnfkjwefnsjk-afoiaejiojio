//Falcon-180B DATASET v1.0 Category: Simple HTTP Proxy ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>

#define MAX_LINE 1024
#define PORT 8080

void error(const char *msg) {
    perror(msg);
    exit(1);
}

int main() {
    int listen_fd, conn_fd;
    struct sockaddr_in serv_addr, cli_addr;

    if ((listen_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
        error("socket failed");

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(PORT);

    if (bind(listen_fd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0)
        error("bind failed");

    if (listen(listen_fd, 5) < 0)
        error("listen failed");

    while (1) {
        if ((conn_fd = accept(listen_fd, (struct sockaddr *)&cli_addr, sizeof(cli_addr))) < 0)
            error("accept failed");

        printf("Connection from %s on port %d\n", inet_ntoa(cli_addr.sin_addr), ntohs(cli_addr.sin_port));

        char buffer[MAX_LINE];
        int n;

        while ((n = read(conn_fd, buffer, MAX_LINE)) > 0) {
            buffer[n] = '\0';
            printf("Received: %s", buffer);

            if (write(conn_fd, buffer, n) < 0)
                error("write failed");
        }

        close(conn_fd);
    }

    return 0;
}