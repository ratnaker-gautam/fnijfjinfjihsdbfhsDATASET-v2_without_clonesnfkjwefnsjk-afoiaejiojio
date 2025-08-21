//Falcon2-11B DATASET v1.0 Category: Automated Fortune Teller ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/time.h>
#include <sys/types.h>
#include <pthread.h>

struct timeval tv;

int fortune_thread(void *args)
{
    int i = 0;
    int rand_number = 0;
    int random_range = 0;
    int fortune_number = 0;
    int fortune_message[8][2] = {{0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0}, {0,0}};

    while (i < 8)
    {
        srand(time(NULL));
        random_range = rand() % 4 + 1;

        if (random_range == 1)
        {
            fortune_number = rand() % 10 + 1;
        }
        else if (random_range == 2)
        {
            fortune_number = rand() % 20 + 1;
        }
        else if (random_range == 3)
        {
            fortune_number = rand() % 30 + 1;
        }
        else if (random_range == 4)
        {
            fortune_number = rand() % 40 + 1;
        }

        fortune_message[i][0] = fortune_number;
        fortune_message[i][1] = "Your fortune is: ";

        printf("%s%d\n", fortune_message[i][1], fortune_message[i][0]);
        sleep(1);
        i++;
    }
    return 0;
}

int main()
{
    pthread_t thread1;

    if (pthread_create(&thread1, NULL, fortune_thread, NULL)!= 0)
    {
        printf("Thread creation failed.\n");
        return 1;
    }

    pthread_join(thread1, NULL);
    return 0;
}