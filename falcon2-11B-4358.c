//Falcon2-11B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: multi-threaded
#include <stdio.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ALIENS 100

int num_aliens = NUM_ALIENS;
int num_threads = NUM_THREADS;

int alien_probability(int thread_id)
{
    int num_aliens_in_thread = 0;
    int alien_prob = 0;

    while (num_aliens > 0)
    {
        int alien_rand = rand() % 100;

        if (alien_rand <= 5)
        {
            num_aliens_in_thread++;
            num_aliens--;
        }
    }

    alien_prob = num_aliens_in_thread / num_aliens;

    return alien_prob;
}

void* alien_probability_thread(void* thread_id)
{
    int thread_id_val = *((int*)thread_id);
    int alien_prob = alien_probability(thread_id_val);

    printf("Thread %d: Alien probability is %.2f\n", thread_id_val, alien_prob);
}

int main()
{
    pthread_t threads[NUM_THREADS];

    int thread_ids[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++)
    {
        thread_ids[i] = i;
    }

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_create(&threads[i], NULL, alien_probability_thread, (void*)&thread_ids[i]);
    }

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    return 0;
}