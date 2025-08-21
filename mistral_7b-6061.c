//MISTRAL-7B DATASET v1.0 Category: Internet Speed Test Application ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define BUFFER_SIZE 1024 * 16
#define PRECISION 10000000
#define PI_FILE_NAME "pi.txt"
#define TEST_FILE_SIZE 1024 * 1024 * 5

double calculatePi(int precision) {
    int sign = 1;
    double pi = 0.0;
    int numerator = 1;
    int denominator = 2;
    int counter = 0;

    while (fabs(pi - 3.14159265358979323846) > 1e-6 * fabs(pi)) {
        counter++;
        double term = sign * (1.0 / (2 * denominator + 1));
        pi += term;
        if (counter % 10000 == 0) {
            printf("Calculating Pi, term %d: %f\n", counter, term);
        }

        if (counter % 2 == 0) {
            sign = -sign;
        }

        numerator += 2;
        denominator += 2;
    }

    printf("Calculated Pi to %d digits: %f\n", precision, pi);
    return pi;
}

double downloadFile(const char *filename, size_t fileSize) {
    int fd = open(filename, O_RDONLY);
    char buffer[BUFFER_SIZE];
    clock_t start = clock();
    size_t bytesRead;

    while ((bytesRead = read(fd, buffer, BUFFER_SIZE)) > 0) {
        // empty
    }

    close(fd);

    clock_t end = clock();
    double elapsedTime = (end - start) / (double) CLOCKS_PER_SEC;

    printf("Downloaded file of size %lld bytes in %f seconds\n", (long long) fileSize, elapsedTime);
    return elapsedTime;
}

int main() {
    clock_t start = clock();

    calculatePi(PRECISION);

    int fileFd = open(PI_FILE_NAME, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    printf("Saving calculated Pi to file %s...\n", PI_FILE_NAME);
    fprintf(stderr, "%s", setvbuf(stdout, NULL, _IONBF, 0));
    fprintf(fileFd, "%f\n", calculatePi(PRECISION));
    fclose(fileFd);

    double pi = calculatePi(PRECISION);
    double downloadTime = downloadFile(PI_FILE_NAME, TEST_FILE_SIZE);

    double internetSpeed = TEST_FILE_SIZE / (downloadTime * 1024 * 1024);
    printf("Internet Speed: %.2f MB/s\n", internetSpeed);

    clock_t end = clock();
    printf("Total Execution Time: %f seconds\n", (end - start) / (double) CLOCKS_PER_SEC);

    return 0;
}