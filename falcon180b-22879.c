//Falcon-180B DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define N 100
#define M 200
#define P 101
#define Q 103

int gcd(int a, int b) {
    if (b == 0) {
        return a;
    }
    return gcd(b, a % b);
}

int get_random_number(int n) {
    return rand() % n;
}

void *generate_key(void *arg) {
    int *thread_id = arg;
    int i;
    int p_minus_1 = P - 1;
    int q_minus_1 = Q - 1;
    int n = P * Q;
    int phi_n = (P - 1) * (Q - 1);
    int e = get_random_number(phi_n);
    while (gcd(e, phi_n)!= 1) {
        e = get_random_number(phi_n);
    }
    int d = get_random_number(phi_n);
    while (gcd(d, phi_n)!= 1) {
        d = get_random_number(phi_n);
    }
    printf("Thread %d generated public key: (%d, %d)\n", *thread_id, e, n);
    printf("Thread %d generated private key: (%d, %d)\n", *thread_id, d, n);
}

int main() {
    pthread_t threads[N];
    int thread_id[N];
    int i;
    for (i = 0; i < N; i++) {
        pthread_create(&threads[i], NULL, generate_key, (void *)&thread_id[i]);
        printf("Thread %d created\n", i);
        sleep(1);
    }
    for (i = 0; i < N; i++) {
        pthread_join(threads[i], NULL);
        printf("Thread %d joined\n", i);
        sleep(1);
    }
    return 0;
}