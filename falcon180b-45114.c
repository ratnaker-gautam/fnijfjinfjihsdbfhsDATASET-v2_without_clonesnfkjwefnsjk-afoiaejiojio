//Falcon-180B DATASET v1.0 Category: File Encyptor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

#define NUM_THREADS 4
#define BUFFER_SIZE 1024

void *encrypt_file(void *arg) {
    FILE *file = (FILE *) arg;
    char buffer[BUFFER_SIZE];
    while (fgets(buffer, BUFFER_SIZE, file)!= NULL) {
        int len = strlen(buffer);
        for (int i = 0; i < len; i++) {
            char c = buffer[i];
            if (c >= 'a' && c <= 'z') {
                c = c + 13;
            } else if (c >= 'A' && c <= 'Z') {
                c = c + 13;
            }
            buffer[i] = c;
        }
        fputs(buffer, stdout);
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc < 3) {
        printf("Usage: %s <input_file> <output_file>\n", argv[0]);
        return 1;
    }

    FILE *input_file = fopen(argv[1], "r");
    if (input_file == NULL) {
        printf("Error opening input file.\n");
        return 1;
    }

    FILE *output_file = fopen(argv[2], "w");
    if (output_file == NULL) {
        printf("Error opening output file.\n");
        return 1;
    }

    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, encrypt_file, input_file);
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    fclose(input_file);
    fclose(output_file);
    return 0;
}