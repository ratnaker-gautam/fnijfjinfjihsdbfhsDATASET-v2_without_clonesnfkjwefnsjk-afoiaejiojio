//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <sys/time.h>
#include <unistd.h>

#define DATA_SIZE (1024 * 1024 * 10) // 10 Megabytes
#define DOWNLOAD_PORT 8080
#define UPLOAD_PORT 8081

void *download_speed_test(void *arg) {
    struct timeval start, end;
    char *data = malloc(DATA_SIZE);
    memset(data, 'A', DATA_SIZE); // Simulating a download of data

    gettimeofday(&start, NULL);
    
    // Simulate download process
    usleep(1000000); // Simulating delay of 1 second for download

    gettimeofday(&end, NULL);
    
    free(data);
    
    long seconds = end.tv_sec - start.tv_sec;
    long microseconds = end.tv_usec - start.tv_usec;
    double elapsed = seconds + microseconds / 1e6;

    printf("Download speed test finished.\n");
    printf("Downloaded %d bytes in %.2f seconds.\n", DATA_SIZE, elapsed);
    printf("Download speed: %.2f Mbps\n", (DATA_SIZE * 8) / (elapsed * 1e6));

    return NULL;
}

void *upload_speed_test(void *arg) {
    struct timeval start, end;
    char *data = malloc(DATA_SIZE);
    memset(data, 'B', DATA_SIZE); // Simulating upload of data

    gettimeofday(&start, NULL);
    
    // Simulate upload process
    usleep(500000); // Simulating delay of 0.5 seconds for upload

    gettimeofday(&end, NULL);
    
    free(data);
    
    long seconds = end.tv_sec - start.tv_sec;
    long microseconds = end.tv_usec - start.tv_usec;
    double elapsed = seconds + microseconds / 1e6;

    printf("Upload speed test finished.\n");
    printf("Uploaded %d bytes in %.2f seconds.\n", DATA_SIZE, elapsed);
    printf("Upload speed: %.2f Mbps\n", (DATA_SIZE * 8) / (elapsed * 1e6));

    return NULL;
}

int main() {
    pthread_t download_thread, upload_thread;

    printf("Starting Internet Speed Test Application...\n");

    // Create download thread
    if (pthread_create(&download_thread, NULL, download_speed_test, NULL) != 0) {
        perror("Failed to create download thread");
        return 1;
    }

    // Create upload thread
    if (pthread_create(&upload_thread, NULL, upload_speed_test, NULL) != 0) {
        perror("Failed to create upload thread");
        return 1;
    }

    // Wait for both threads to finish
    pthread_join(download_thread, NULL);
    pthread_join(upload_thread, NULL);

    printf("Internet Speed Test Completed.\n");
    return 0;
}