//Gemma-7B DATASET v1.0 Category: Digital Watermarking ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_WATERMARK_LEN 256

typedef struct watermark_packet {
    char data[MAX_WATERMARK_LEN];
    int size;
} watermark_packet;

void watermark_add(watermark_packet *packet, char *watermarks)
{
    int i = 0;
    packet->size = strlen(watermarks);
    memcpy(packet->data, watermarks, packet->size);
    for (i = packet->size; i < MAX_WATERMARK_LEN; i++) {
        packet->data[i] = 0;
    }
}

int watermark_detect( watermark_packet *packet, char *watermarks)
{
    int i = 0;
    if (packet->size != strlen(watermarks)) {
        return -1;
    }
    for (i = 0; i < packet->size; i++) {
        if (packet->data[i] != watermarks[i]) {
            return -1;
        }
    }
    return 0;
}

int main()
{
    char watermark_data[] = "This is a secret watermark";
    watermark_packet packet;
     watermark_add(&packet, watermark_data);

    if (watermark_detect(&packet, watermark_data) == 0) {
        printf("Watermark detected!\n");
    } else {
        printf("Watermark not detected.\n");
    }

    return 0;
}