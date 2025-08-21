//GPT-4o-mini DATASET v1.0 Category: Internet Speed Test Application ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define FILE_SIZE 50000000 // 50 MB file size for testing
#define BUFFER_SIZE 4096 // Buffer size for downloading

void printHeader() {
    printf("****************************************\n");
    printf("*          Retro Internet Speed Test   *\n");
    printf("****************************************\n");
    printf("Testing your internet speed...\n");
    printf("Downloading a simulated file of %d bytes...\n", FILE_SIZE);
}

void printProgress(long bytesDownloaded, long totalBytes) {
    int progress = (int)(((float)bytesDownloaded / totalBytes) * 50); // progress bar size is 50
    printf("\rProgress: [");
    for (int i = 0; i < progress; i++) {
        printf("#");
    }
    for (int i = progress; i < 50; i++) {
        printf(" ");
    }
    printf("] %ld/%ld bytes downloaded.", bytesDownloaded, totalBytes);
    fflush(stdout);
}

double simulateDownload(long totalBytes) {
    char buffer[BUFFER_SIZE];
    long bytesDownloaded = 0;
    clock_t startTime, endTime;
    startTime = clock();

    // Simulate the process of downloading the file in chunks
    while (bytesDownloaded < totalBytes) {
        // Simulate network delay and file download
        usleep(50000); // Sleep for 50 milliseconds
        long bytesToDownload = (totalBytes - bytesDownloaded > BUFFER_SIZE) ? BUFFER_SIZE : (totalBytes - bytesDownloaded);
        
        // Simulate reading data into the buffer
        memset(buffer, 0, bytesToDownload);
        
        bytesDownloaded += bytesToDownload;
        printProgress(bytesDownloaded, totalBytes);
    }

    endTime = clock();
    double timeTaken = ((double)(endTime - startTime)) / CLOCKS_PER_SEC; // total time in seconds
    return timeTaken;
}

void calculateSpeed(double timeTaken) {
    double speedInMbps = (FILE_SIZE / (1024.0 * 1024.0)) / timeTaken; // Speed in MB/s
    printf("\n\nDownload finished in %.2f seconds.\n", timeTaken);
    printf("Your internet speed is: %.2f Mbps\n", speedInMbps);
}

int main() {
    printHeader();
    
    // Start the speed test
    double timeTaken = simulateDownload(FILE_SIZE);
    
    // Calculate and display the speed
    calculateSpeed(timeTaken);
   
    printf("\nThank you for using the Retro Internet Speed Test!\n");
    printf("****************************************\n");
    return 0;
}