//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define BUFFER_SIZE 1024
#define PORT "80"

void scan_networks(char *ip_address) {
    struct hostent *host;
    struct in_addr **addr_list;
    char hostname[NI_MAXHOST];
    int i;

    if ((host = gethostbyname(ip_address)) == NULL) {
        printf("Error: Invalid IP address\n");
        return;
    }

    addr_list = (struct in_addr **)host->h_addr_list;

    for (i = 0; addr_list[i]!= NULL; i++) {
        printf("Scanning network: %s\n", inet_ntoa(*addr_list[i]));
        scan_network(inet_ntoa(*addr_list[i]));
    }
}

void scan_network(char *ip_address) {
    int sock;
    struct sockaddr_in server;
    char buffer[BUFFER_SIZE];
    int bytes_received;

    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1) {
        printf("Error: Socket creation failed\n");
        return;
    }

    server.sin_family = AF_INET;
    server.sin_port = htons(atoi(PORT));
    server.sin_addr.s_addr = inet_addr(ip_address);

    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error: Connection failed\n");
        close(sock);
        return;
    }

    printf("Connected to %s\n", inet_ntoa(server.sin_addr));

    while ((bytes_received = recv(sock, buffer, BUFFER_SIZE, 0)) > 0) {
        buffer[bytes_received] = '\0';
        printf("%s", buffer);
    }

    close(sock);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s IP_address\n", argv[0]);
        return 1;
    }

    scan_networks(argv[1]);

    return 0;
}