//Falcon2-11B DATASET v1.0 Category: QR code reader ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <errno.h>
#include <fcntl.h>
#include <unistd.h>
#include <math.h>

#define MAX_BUFFER_SIZE 1024
#define MIN_QR_DISTANCE 100
#define MAX_QR_DISTANCE 300

int main(int argc, char *argv[]) {
    if (argc!= 2) {
        printf("Usage: %s <image_file>\n", argv[0]);
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        perror("Error opening file");
        return 1;
    }

    int qr_distance = 0;
    int buffer_size = 0;
    char buffer[MAX_BUFFER_SIZE];

    while (fgets(buffer, MAX_BUFFER_SIZE, fp)!= NULL) {
        buffer_size = strlen(buffer);

        if (buffer_size < MIN_QR_DISTANCE) {
            continue;
        }

        if (buffer_size > MAX_QR_DISTANCE) {
            continue;
        }

        int qr_distance_diff = (int)sqrt(pow(buffer_size - MIN_QR_DISTANCE, 2) + pow(buffer_size - MAX_QR_DISTANCE, 2));

        if (qr_distance_diff < qr_distance) {
            qr_distance = qr_distance_diff;
        }
    }

    fclose(fp);
    printf("QR distance: %d\n", qr_distance);
    return 0;
}