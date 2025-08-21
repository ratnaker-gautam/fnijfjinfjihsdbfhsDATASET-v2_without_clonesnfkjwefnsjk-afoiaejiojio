//Falcon-180B DATASET v1.0 Category: Wi-Fi Signal Strength Analyzer ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>

#define MAX 10
#define PORT "3490"

int sock;
int addrlen;
struct sockaddr_in serv_addr;
char buffer[1025];

void *thread(void *arg) {
    int i;
    for(i=0;i<10;i++) {
        send(sock, "GET / HTTP/1.0\r\n\r\n", 18, 0);
        memset(buffer, 0, sizeof(buffer));
        recv(sock, buffer, sizeof(buffer), 0);
        printf("%s", buffer);
    }
    close(sock);
    pthread_exit(0);
}

int main() {
    int i;
    pthread_t thread_id[MAX];

    addrlen = sizeof(serv_addr);
    if((sock=socket(AF_INET, SOCK_STREAM, 0))<0) {
        printf("socket failed");
        exit(0);
    }

    if(inet_pton(AF_INET, "192.168.43.1", &serv_addr.sin_addr)<=0) {
        printf("Invalid address/ Address not supported");
        exit(0);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(3490);

    if(connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr))<0) {
        printf("connect failed");
        exit(0);
    }

    for(i=0;i<MAX;i++) {
        pthread_create(&thread_id[i], NULL, thread, NULL);
    }

    for(i=0;i<MAX;i++) {
        pthread_join(thread_id[i], NULL);
    }

    close(sock);
    return 0;
}