//Gemma-7B DATASET v1.0 Category: Internet Speed Test Application ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MB 1048576

void main()
{
    int i, n, size = 1, download_size = 0, upload_size = 0, total_size = 0;
    float download_speed, upload_speed, total_speed;
    clock_t start, end;

    system("clear");
    printf("--------------------------------------------------------------------\n");
    printf("           I am the Speed Test Master, Ready to Race!\n");
    printf("--------------------------------------------------------------------\n");

    while (size <= 10)
    {
        start = clock();
        n = download_file(size);
        end = clock();

        download_speed = (n * MB) / (end - start) * 8;
        download_size += n;

        start = clock();
        n = upload_file(size);
        end = clock();

        upload_speed = (n * MB) / (end - start) * 8;
        upload_size += n;

        total_size = download_size + upload_size;
        total_speed = (total_size * MB) / (end - start) * 8;

        printf("--------------------------------------------------------------------\n");
        printf("Download Speed: %.2f Mbps\n", download_speed);
        printf("Upload Speed: %.2f Mbps\n", upload_speed);
        printf("Total Speed: %.2f Mbps\n", total_speed);
        printf("Total Size: %.2f MB\n", total_size);
        printf("--------------------------------------------------------------------\n");

        size++;
    }

    printf("--------------------------------------------------------------------\n");
    printf("Thank you for using the Speed Test Master. Have a nice day!\n");
    printf("--------------------------------------------------------------------\n");

    return 0;
}

int download_file(int size)
{
    return size * MB;
}

int upload_file(int size)
{
    return size * MB;
}