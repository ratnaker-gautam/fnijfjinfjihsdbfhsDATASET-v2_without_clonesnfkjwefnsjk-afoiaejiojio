//GPT-4o-mini DATASET v1.0 Category: Bucket Sort Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_PACKETS 1000
#define NUM_BUCKETS 10
#define MAX_DATA_LENGTH 1024

typedef struct packet {
    float value;
    char data[MAX_DATA_LENGTH];
} Packet;

typedef struct bucket {
    Packet *packets;
    int size;
} Bucket;

void init_buckets(Bucket *buckets, int num_buckets) {
    for (int i = 0; i < num_buckets; i++) {
        buckets[i].packets = (Packet *)malloc(MAX_PACKETS * sizeof(Packet));
        buckets[i].size = 0;
    }
}

void free_buckets(Bucket *buckets, int num_buckets) {
    for (int i = 0; i < num_buckets; i++) {
        free(buckets[i].packets);
    }
}

void bucket_sort(float *data, int n) {
    Bucket buckets[NUM_BUCKETS];
    init_buckets(buckets, NUM_BUCKETS);

    for (int i = 0; i < n; i++) {
        int bucket_index = (int)(data[i] * NUM_BUCKETS) % NUM_BUCKETS;
        strncpy(buckets[bucket_index].packets[buckets[bucket_index].size].data, "Data Packet", MAX_DATA_LENGTH);
        buckets[bucket_index].packets[buckets[bucket_index].size].value = data[i];
        buckets[bucket_index].size++;
    }

    // Sort each bucket
    for (int i = 0; i < NUM_BUCKETS; i++) {
        if (buckets[i].size > 0) {
            // Simple insertion sort within the bucket
            for (int j = 1; j < buckets[i].size; j++) {
                Packet temp = buckets[i].packets[j];
                int k = j - 1;
                while (k >= 0 && buckets[i].packets[k].value > temp.value) {
                    buckets[i].packets[k + 1] = buckets[i].packets[k];
                    k--;
                }
                buckets[i].packets[k + 1] = temp;
            }
        }
    }

    // Gather sorted buckets
    int index = 0;
    for (int i = 0; i < NUM_BUCKETS; i++) {
        for (int j = 0; j < buckets[i].size; j++) {
            data[index++] = buckets[i].packets[j].value;
        }
    }

    free_buckets(buckets, NUM_BUCKETS);
}

void print_packets(float *data, int n) {
    printf("Data Stream (Sorted):\n");
    for (int i = 0; i < n; i++) {
        printf("%.2f\n", data[i]);
    }
}

int main() {
    printf("Initializing Cyberpunk Data Stream...\n");

    // Simulating incoming data packets from a digital street
    int n = 100;
    float data[MAX_PACKETS];
    for (int i = 0; i < n; i++) {
        data[i] = (float)(rand() % 1000) / 1000.0; // Random numbers between 0.0 and 1.0
    }

    printf("Original Data Stream:\n");
    for (int i = 0; i < n; i++) {
        printf("%.2f\n", data[i]);
    }

    // Sort data packets
    bucket_sort(data, n);

    // Print sorted packets
    print_packets(data, n);
    
    printf("Data Stream Sorted Successfully. Ready for transmission.\n");

    return 0;
}