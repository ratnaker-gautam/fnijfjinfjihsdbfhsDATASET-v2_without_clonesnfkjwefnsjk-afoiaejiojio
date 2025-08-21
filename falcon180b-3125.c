//Falcon-180B DATASET v1.0 Category: Wireless Network Scanner ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <netdb.h>
#include <unistd.h>
#include <errno.h>

#define MAX_SSID_LEN 32
#define MAX_SCAN_RESULT_NUM 10

struct scan_result {
    char ssid[MAX_SSID_LEN];
    int signal_strength;
};

int main() {
    int sock = -1;
    struct sockaddr_in server_addr;
    char *server_ip = "192.168.1.1";
    int server_port = 8888;
    char buffer[1024];
    int nbytes;
    int i;
    struct scan_result scan_results[MAX_SCAN_RESULT_NUM];
    int num_results = 0;

    // create socket
    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) {
        printf("socket creation failed\n");
        exit(1);
    }

    // connect to server
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server_port);
    inet_pton(AF_INET, server_ip, &server_addr.sin_addr);

    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        printf("connection failed\n");
        exit(1);
    }

    // send request for scan
    send(sock, "SCAN\n", strlen("SCAN\n"), 0);

    // receive results
    while ((nbytes = recv(sock, buffer, sizeof(buffer), 0)) > 0) {
        char *result = strtok(buffer, "\n");
        while (result!= NULL) {
            if (num_results >= MAX_SCAN_RESULT_NUM) {
                break;
            }
            strcpy(scan_results[num_results].ssid, result);
            result = strtok(NULL, " ");
            scan_results[num_results].signal_strength = atoi(result);
            num_results++;
            result = strtok(NULL, "\n");
        }
    }

    // close socket
    close(sock);

    // print results
    printf("Scan results:\n");
    for (i = 0; i < num_results; i++) {
        printf("%s (%d)\n", scan_results[i].ssid, scan_results[i].signal_strength);
    }

    return 0;
}