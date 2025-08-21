//LLAMA2-13B DATASET v1.0 Category: Port Scanner ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#define PORT_RANGE 1024
#define MAX_HOST_LEN 100

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("Usage: %s <host_ip>\n", argv[0]);
        return 1;
    }

    char *host_ip = argv[1];
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        perror("socket creation failed");
        return 2;
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(1234); // replace with a random port
    inet_pton(AF_INET, host_ip, &server_addr.sin_addr);

    // create a random IP and port for the scanner
    struct sockaddr_in client_addr;
    memset(&client_addr, 0, sizeof(client_addr));
    client_addr.sin_family = AF_INET;
    client_addr.sin_port = htons(rand() % 65536 + 1024);
    inet_pton(AF_INET, "127.0.0.1", &client_addr.sin_addr);

    int try_count = 0;
    int success = 0;

    // perform the port scan
    for (int i = 1; i <= PORT_RANGE; i++) {
        if (connect(sock, (struct sockaddr *)&client_addr, sizeof(client_addr)) == 0) {
            try_count++;
            success++;
            printf("Port %d (%s) is open\n", i, inet_ntoa(client_addr.sin_addr));
        } else {
            // if connection failed, try again
            if (try_count < 3) {
                try_count++;
                continue;
            }
            break;
        }
    }

    // close the socket
    close(sock);

    if (success == PORT_RANGE) {
        printf("All ports (%d) are open\n", PORT_RANGE);
    } else {
        printf("No open ports found\n");
    }

    return 0;
}