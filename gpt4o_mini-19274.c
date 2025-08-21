//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define DOWNLOAD_SIZE_MB 50
#define UPLOAD_SIZE_MB 20
#define BUFFER_SIZE 1024

void simulate_download(int size_mb);
void simulate_upload(int size_mb);
double calculate_speed(int size_kb, double time_taken);

int main() {
    srand(time(NULL));
    
    printf("***************************************\n");
    printf("*       Retro Internet Speed Test     *\n");
    printf("***************************************\n");
    printf("Measuring Download Speed...\n");
    
    simulate_download(DOWNLOAD_SIZE_MB);
    
    printf("Measuring Upload Speed...\n");
    
    simulate_upload(UPLOAD_SIZE_MB);
    
    printf("***************************************\n");
    printf("*     Speed Test Completed!           *\n");
    printf("***************************************\n");
    return 0;
}

void simulate_download(int size_mb) {
    char buffer[BUFFER_SIZE];
    int total_bytes = size_mb * 1024 * 1024; // Convert MB to bytes
    int bytes_transferred = 0;
    clock_t start_time = clock();
    
    printf("Starting download...\n");
    
    while (bytes_transferred < total_bytes) {
        sleep(1); // Simulate time taken to download
        int download_chunk = rand() % (BUFFER_SIZE);
        bytes_transferred += download_chunk;
        if (bytes_transferred > total_bytes) {
            bytes_transferred = total_bytes; // Cap the bytes transferred
        }
    }
    
    clock_t end_time = clock();
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    
    double speed_mbps = calculate_speed(bytes_transferred / 1024, time_taken);
    printf("Downloaded: %.2f MB in %.2f seconds\n", (double)bytes_transferred / (1024 * 1024), time_taken);
    printf("Download Speed: %.2f Mbps\n", speed_mbps);
}

void simulate_upload(int size_mb) {
    char buffer[BUFFER_SIZE];
    int total_bytes = size_mb * 1024 * 1024; // Convert MB to bytes
    int bytes_transferred = 0;
    clock_t start_time = clock();
    
    printf("Starting upload...\n");
    
    while (bytes_transferred < total_bytes) {
        sleep(1); // Simulate time taken to upload
        int upload_chunk = rand() % (BUFFER_SIZE);
        bytes_transferred += upload_chunk;
        if (bytes_transferred > total_bytes) {
            bytes_transferred = total_bytes; // Cap the bytes transferred
        }
    }
   
    clock_t end_time = clock();
    double time_taken = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    
    double speed_mbps = calculate_speed(bytes_transferred / 1024, time_taken);
    printf("Uploaded: %.2f MB in %.2f seconds\n", (double)bytes_transferred / (1024 * 1024), time_taken);
    printf("Upload Speed: %.2f Mbps\n", speed_mbps);
}

double calculate_speed(int size_kb, double time_taken) {
    if (time_taken == 0) return 0; // Prevent division by zero
    return ((double)size_kb / time_taken) * 8 / 1024; // Convert to Mbps
}