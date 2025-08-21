//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <unistd.h>
#include <errno.h>

#define MAX_DATA_SIZE 1024
#define QOS_PORT 1234

int main() {
    int sock;
    struct sockaddr_in serv_addr;
    int opt = 1;
    char buffer[MAX_DATA_SIZE];

    // Create socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == 0) {
        perror("socket failed");
        exit(EXIT_FAILURE);
    }

    // Set options on the socket
    if (setsockopt(sock, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        perror("setsockopt");
        exit(EXIT_FAILURE);
    }

    memset(&serv_addr, 0, sizeof(serv_addr));
    serv_addr.sin_family = AF_INET;
    serv_addr.sin_addr.s_addr = INADDR_ANY;
    serv_addr.sin_port = htons(QOS_PORT);

    // Bind the socket
    if (bind(sock, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("bind failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        // Receive data from client
        memset(buffer, 0, MAX_DATA_SIZE);
        int len = recvfrom(sock, buffer, MAX_DATA_SIZE, 0, NULL, NULL);
        if (len <= 0) {
            perror("recvfrom");
            exit(EXIT_FAILURE);
        }

        // Check QoS parameters
        int qos_type = *(int *)buffer;
        int qos_value = *(int *)(buffer + sizeof(int));

        switch (qos_type) {
            case 1:
                // Bandwidth
                printf("Bandwidth: %d kbps\n", qos_value);
                break;
            case 2:
                // Latency
                printf("Latency: %d ms\n", qos_value);
                break;
            case 3:
                // Packet loss
                printf("Packet loss: %d%%\n", qos_value);
                break;
            default:
                // Invalid QoS type
                printf("Invalid QoS type: %d\n", qos_type);
                break;
        }
    }

    close(sock);
    return 0;
}