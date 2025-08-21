//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <pthread.h>

#define BUF_SIZE 1024
#define INTERVAL 1000 //ms

char *iface = "wlan0";
int sock;
int flag = 0;

void *thread_func(void *param) {
    while (flag == 0) {
        sleep(INTERVAL);
        int fd = open("/proc/net/wireless", O_RDWR);
        if (fd == -1) {
            printf("Error opening wireless file\n");
            exit(1);
        }

        char buf[BUF_SIZE];
        memset(buf, 0, BUF_SIZE);
        read(fd, buf, BUF_SIZE);
        close(fd);

        char *token = strtok(buf, "\n");
        while (token!= NULL) {
            if (strstr(token, "wlan0")) {
                char *ssid = strtok(token, " ");
                int rssi = atoi(strtok(NULL, " "));
                printf("SSID: %s, RSSI: %d\n", ssid, rssi);
            }
            token = strtok(NULL, "\n");
        }
    }
}

int main() {
    pthread_t tid;

    sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock == -1) {
        printf("Error creating socket\n");
        exit(1);
    }

    struct sockaddr_in server_addr;
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr);

    connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr));

    pthread_create(&tid, NULL, thread_func, NULL);

    while (1) {
        char buf[BUF_SIZE];
        memset(buf, 0, BUF_SIZE);
        read(sock, buf, BUF_SIZE);
        printf("Received: %s\n", buf);
    }

    close(sock);
    return 0;
}