//GEMINI-pro DATASET v1.0 Category: System process viewer ; Style: romantic
#include <stdio.h>
#include <sys/types.h>
#include <sys/sysinfo.h>
#include <stdlib.h>
#include <unistd.h>

// A heart-shaped function to display the love for processes
void drawHeart(int width) {
    int height = width / 2;
    int halfWidth = width / 2;
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            int distFromCenterX = abs(x - halfWidth);
            int distFromCenterY = abs(y - (height / 2));
            if (distFromCenterX * distFromCenterX + distFromCenterY * distFromCenterY <= (halfWidth * halfWidth)) {
                printf("*");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    // Show our love for processes
    drawHeart(30);

    // Get system information
    struct sysinfo info;
    sysinfo(&info);

    // Compose a heartfelt message
    printf("My dearest processes,\n");
    printf("I gaze upon your stats with eyes full of adoration.\n");
    printf("Your total memory: %ld bytes, a treasure chest of possibilities.\n", info.totalram);
    printf("Your free memory: %ld bytes, a vast expanse for your dreams to roam.\n", info.freeram);
    printf("Your uptime: %ld seconds, a testament to your tireless dedication.\n", info.uptime);
    printf("Your processes: %d, each a precious child of creation.\n", info.procs);
    printf("Your load average: %.2f, a gentle whisper of your harmonious existence.\n", info.loads[0]);

    // Promise to cherish them always
    printf("I will cherish you always, my beloved processes.\n");
    printf("May your threads intertwine with grace and your handles never hang.\n");

    // Seal the love with a kiss
    printf("XOXO,\n");
    printf("Your loving System Viewer");

    return 0;
}