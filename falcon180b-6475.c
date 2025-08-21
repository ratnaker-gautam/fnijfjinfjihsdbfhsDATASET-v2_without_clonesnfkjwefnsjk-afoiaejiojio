//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <unistd.h>
#include <time.h>
#include <errno.h>

#define SERVER_PORT 8080
#define BUFFER_SIZE 1024

int main() {
    int client_socket, valread, sd;
    int opt = 1;
    struct sockaddr_in address;
    char buffer[BUFFER_SIZE];

    sd = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);

    if (sd == -1) {
        printf("socket failed");
        exit(EXIT_FAILURE);
    }

    if (setsockopt(sd, SOL_SOCKET, SO_REUSEADDR | SO_REUSEPORT, &opt, sizeof(opt))) {
        printf("setsockopt");
        exit(EXIT_FAILURE);
    }

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(SERVER_PORT);

    if (bind(sd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        printf("bind failed");
        exit(EXIT_FAILURE);
    }

    while (1) {
        valread = recvfrom(sd, buffer, BUFFER_SIZE, 0, NULL, NULL);
        if (valread <= 0) {
            printf("recvfrom");
            exit(EXIT_FAILURE);
        }
        printf("Received message: %s\n", buffer);
    }

    close(sd);
    return 0;
}