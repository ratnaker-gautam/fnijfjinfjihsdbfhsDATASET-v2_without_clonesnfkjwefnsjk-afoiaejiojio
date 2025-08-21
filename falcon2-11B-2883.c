//Falcon2-11B DATASET v1.0 Category: Text to Morse code conversion ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_WORD_LENGTH 10
#define MAX_TEXT_LENGTH 1000

typedef struct {
    char text[MAX_TEXT_LENGTH];
    char morse_code[MAX_TEXT_LENGTH];
    pthread_mutex_t mutex;
} conversion_data;

void* morse_code_thread(void* arg) {
    conversion_data* data = (conversion_data*)arg;
    int i = 0;
    int len = strlen(data->text);
    char temp[len + 1];
    for (i = 0; i < len; i++) {
        sprintf(temp, "%c", data->text[i]);
        strcat(data->morse_code, temp);
        strcat(data->morse_code, " ");
    }
    data->morse_code[len] = '\0';
    pthread_exit(NULL);
}

void* morse_code_thread_reverse(void* arg) {
    conversion_data* data = (conversion_data*)arg;
    int i = 0;
    int len = strlen(data->morse_code);
    char temp[len + 1];
    for (i = 0; i < len; i++) {
        sprintf(temp, "%c", data->morse_code[i]);
        strcat(data->text, temp);
        strcat(data->text, " ");
    }
    data->text[len] = '\0';
    pthread_exit(NULL);
}

void* morse_code_thread_reverse_mutable(void* arg) {
    conversion_data* data = (conversion_data*)arg;
    int i = 0;
    int len = strlen(data->morse_code);
    char temp[len + 1];
    for (i = 0; i < len; i++) {
        sprintf(temp, "%c", data->morse_code[i]);
        strcat(data->text, temp);
        strcat(data->text, " ");
    }
    data->text[len] = '\0';
    pthread_exit(NULL);
}

int main() {
    conversion_data data;
    memset(&data, 0, sizeof(data));

    pthread_t morse_code_thread_id;
    pthread_t morse_code_thread_reverse_id;
    pthread_t morse_code_thread_reverse_mutable_id;

    pthread_create(&morse_code_thread_id, NULL, morse_code_thread, &data);
    pthread_create(&morse_code_thread_reverse_id, NULL, morse_code_thread_reverse, &data);
    pthread_create(&morse_code_thread_reverse_mutable_id, NULL, morse_code_thread_reverse_mutable, &data);

    pthread_join(morse_code_thread_id, NULL);
    pthread_join(morse_code_thread_reverse_id, NULL);
    pthread_join(morse_code_thread_reverse_mutable_id, NULL);

    printf("%s\n", data.text);
    return 0;
}