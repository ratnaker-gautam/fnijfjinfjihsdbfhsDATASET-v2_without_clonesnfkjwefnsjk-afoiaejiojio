//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/ioctl.h>
#include <linux/wireless.h>
#include <math.h>

#define BUF_SIZE 1024

int main() {
    int sock = socket(PF_INET, SOCK_DGRAM, IPPROTO_UDP);
    struct sockaddr_in server;
    char buffer[BUF_SIZE];
    int bytes_received;
    char *token;

    server.sin_family = AF_INET;
    server.sin_port = htons(12345);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    while(1) {
        memset(buffer, 0, BUF_SIZE);
        bytes_received = recvfrom(sock, buffer, BUF_SIZE, 0, (struct sockaddr *)&server, sizeof(server));

        if(strcmp(buffer, "GET_WIFI_SIGNAL_STRENGTH") == 0) {
            int i;
            FILE *fp;
            char *line = NULL;
            size_t len = 0;
            ssize_t read;

            fp = fopen("/proc/net/wireless", "r");
            if(fp == NULL) {
                sendto(sock, "ERROR", strlen("ERROR"), 0, (struct sockaddr *)&server, sizeof(server));
            } else {
                sendto(sock, "OK", strlen("OK"), 0, (struct sockaddr *)&server, sizeof(server));

                while((read = getline(&line, &len, fp))!= -1) {
                    if(strstr(line, "Link Quality")!= NULL) {
                        token = strtok(line, ":");
                        token = strtok(NULL, ":");
                        int signal_strength = atoi(token);
                        sprintf(buffer, "WIFI_SIGNAL_STRENGTH:%d", signal_strength);
                        sendto(sock, buffer, strlen(buffer), 0, (struct sockaddr *)&server, sizeof(server));
                    }
                }

                fclose(fp);
            }
        }
    }

    return 0;
}