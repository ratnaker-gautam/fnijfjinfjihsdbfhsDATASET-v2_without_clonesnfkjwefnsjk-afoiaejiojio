//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <netinet/tcp.h>
#include <netdb.h>
#include <unistd.h>
#include <time.h>

#define MAX_DATA_SIZE 1024
#define QOS_PORT 1234
#define QOS_IP "127.0.0.1"
#define QOS_INTERVAL 5

int main() {
    int sock;
    struct sockaddr_in server_addr;
    char data[MAX_DATA_SIZE];
    int data_size;
    int qos_interval_ms = QOS_INTERVAL * 1000;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock == -1) {
        printf("Error opening socket\n");
        exit(1);
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(QOS_PORT);
    inet_pton(AF_INET, QOS_IP, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    while (1) {
        memset(data, 0, sizeof(data));
        data_size = recv(sock, data, MAX_DATA_SIZE, 0);

        if (data_size <= 0) {
            printf("Error receiving data\n");
            exit(1);
        }

        printf("Received data: %s\n", data);
        usleep(qos_interval_ms);
    }

    close(sock);
    return 0;
}