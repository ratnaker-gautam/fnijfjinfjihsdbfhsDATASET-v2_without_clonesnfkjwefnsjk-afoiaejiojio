//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <errno.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int sock, n;
    struct sockaddr_in server;
    char buffer[BUF_SIZE];
    char cmd[BUF_SIZE];
    char *token;
    int i;
    int wifi_strength;
    
    sock = socket(AF_INET, SOCK_STREAM, 0);
    
    if (sock == -1) {
        printf("Error creating socket\n");
        return 1;
    }
    
    server.sin_family = AF_INET;
    server.sin_port = htons(8080);
    
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);
    
    if (connect(sock, (struct sockaddr *)&server, sizeof(server)) == -1) {
        printf("Error connecting to server\n");
        return 1;
    }
    
    printf("Connected to server\n");
    
    while (1) {
        memset(buffer, 0, BUF_SIZE);
        memset(cmd, 0, BUF_SIZE);
        
        n = read(sock, buffer, BUF_SIZE);
        
        if (n <= 0) {
            printf("Error reading from server\n");
            break;
        }
        
        strcpy(cmd, buffer);
        token = strtok(cmd, " ");
        
        while (token!= NULL) {
            if (strcmp(token, "wifi_strength") == 0) {
                token = strtok(NULL, " ");
                wifi_strength = atoi(token);
                printf("Wi-Fi signal strength: %d\n", wifi_strength);
            }
            
            token = strtok(NULL, " ");
        }
    }
    
    close(sock);
    
    return 0;
}