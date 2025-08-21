//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <errno.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];
    int n;
    int max_signal_strength = 0;
    int current_signal_strength = 0;

    if (argc!= 2) {
        printf("Usage:./program <server_ip>\n");
        exit(1);
    }

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(80);
    inet_pton(AF_INET, argv[1], &server_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        printf("Error connecting to server\n");
        exit(1);
    }

    while ((n = read(sockfd, buffer, BUFFER_SIZE)) > 0) {
        buffer[n] = '\0';
        if (strstr(buffer, "Wi-Fi Signal Strength:")!= NULL) {
            sscanf(buffer, "Wi-Fi Signal Strength: %d", &current_signal_strength);
            if (current_signal_strength > max_signal_strength) {
                max_signal_strength = current_signal_strength;
            }
        }
    }

    close(sockfd);

    printf("Max Wi-Fi Signal Strength: %d\n", max_signal_strength);

    return 0;
}