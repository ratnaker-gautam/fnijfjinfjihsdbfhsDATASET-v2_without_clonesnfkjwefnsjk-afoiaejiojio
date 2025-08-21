//Falcon-180B DATASET v1.0 Category: Network Quality of Service (QoS) monitor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>

#define BUFFER_SIZE 1024
#define QOS_FILE "/proc/net/prio"

int main() {
    int fd, nbytes;
    char buffer[BUFFER_SIZE];
    char filename[20];
    int prio[8];
    int i, j;

    for(i=0; i<8; i++) {
        prio[i] = 0;
    }

    for(i=0; i<8; i++) {
        sprintf(filename, "prio%d", i);
        fd = open(filename, O_RDONLY);
        if(fd == -1) {
            perror("Error opening file");
            exit(1);
        }

        nbytes = read(fd, buffer, BUFFER_SIZE);
        if(nbytes == -1) {
            perror("Error reading file");
            exit(1);
        }

        for(j=0; j<nbytes; j++) {
            if(buffer[j] == '\n') {
                prio[i] = atoi(buffer);
                break;
            }
        }

        close(fd);
    }

    printf("Priority\tBandwidth\n");
    for(i=0; i<8; i++) {
        printf("%d\t\t", prio[i]);
    }

    return 0;
}