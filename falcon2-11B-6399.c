//Falcon2-11B DATASET v1.0 Category: Intrusion detection system ; Style: shape shifting
#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <string.h>

#define PORT 8080
#define MAX_PACKET_SIZE 1024

int main(int argc, char *argv[]) {
    struct sockaddr_in server_addr;
    int listen_sock, conn_sock, n;
    char buf[MAX_PACKET_SIZE];
    struct sockaddr_in client_addr;
    socklen_t addr_size;

    listen_sock = socket(AF_INET, SOCK_STREAM, 0);
    if (listen_sock < 0) {
        perror("listen");
        return 1;
    }

    bzero(&server_addr, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(listen_sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("bind");
        return 1;
    }

    if (listen(listen_sock, 5) < 0) {
        perror("listen");
        return 1;
    }

    while (1) {
        addr_size = sizeof(client_addr);
        conn_sock = accept(listen_sock, (struct sockaddr *)&client_addr, &addr_size);
        if (conn_sock < 0) {
            perror("accept");
            continue;
        }

        n = read(conn_sock, buf, MAX_PACKET_SIZE);
        if (n < 0) {
            perror("read");
            continue;
        }

        printf("Received: %s\n", buf);

        if (strstr(buf, "admin")!= NULL) {
            printf("Detected potential intrusion attempt!\n");
            // Perform intrusion detection measures here
        } else {
            printf("No intrusion detected.\n");
        }

        close(conn_sock);
    }

    close(listen_sock);
    return 0;
}