//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <SSID>\n", argv[0]);
        exit(1);
    }

    char *ssid = argv[1];
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(7);
    inet_pton(AF_INET, "224.0.0.0", &server_addr.sin_addr);

    char buffer[BUFFER_SIZE];
    memset(buffer, 0, BUFFER_SIZE);
    snprintf(buffer, BUFFER_SIZE, "M-SEARCH * HTTP/1.1\r\n"
                                 "HOST: %s:7\r\n"
                                 "MAN: \"ssdp:discover\"\r\n"
                                 "ST: wifi\r\n"
                                 "USN: uuid:%s\r\n"
                                 "\r\n",
                                 inet_ntoa(server_addr.sin_addr),
                                 argv[1]);

    sendto(sock, buffer, strlen(buffer), 0, (struct sockaddr *)&server_addr, sizeof(server_addr));

    char response[BUFFER_SIZE];
    memset(response, 0, BUFFER_SIZE);
    int bytes_received = recv(sock, response, BUFFER_SIZE, 0);

    if (bytes_received > 0) {
        printf("Received response:\n%s\n", response);
    } else {
        printf("No response received\n");
    }

    close(sock);
    return 0;
}