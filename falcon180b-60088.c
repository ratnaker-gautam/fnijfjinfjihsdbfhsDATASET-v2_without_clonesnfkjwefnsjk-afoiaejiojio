//Falcon-180B DATASET v1.0 Category: Port Scanner ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define MAX_THREADS 64
#define BUFFER_SIZE 1024

int scan_port(int sock, int port) {
    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);

    int bytes_received = recv(sock, buffer, BUFFER_SIZE, 0);
    if (bytes_received <= 0) {
        return 0;
    }

    if (strstr(buffer, "HTTP/1.1 200 OK")!= NULL) {
        printf("Port %d is open\n", port);
        return 1;
    }

    return 0;
}

void *scan_thread(void *data) {
    int *port = data;
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == -1) {
        printf("Failed to create socket\n");
        exit(1);
    }

    struct sockaddr_in server;
    memset(&server, 0, sizeof(server));
    server.sin_family = AF_INET;
    server.sin_port = htons(*port);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Failed to connect to %d\n", *port);
        close(sock);
        exit(1);
    }

    int result = scan_port(sock, *port);
    close(sock);

    if (result == 1) {
        printf("Scan complete\n");
        exit(0);
    }
}

int main() {
    int ports[] = {80, 443, 8080, 8443};
    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < sizeof(ports)/sizeof(ports[0]); i++) {
        pthread_create(&threads[i], NULL, scan_thread, &ports[i]);
    }

    for (int i = 0; i < sizeof(ports)/sizeof(ports[0]); i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}