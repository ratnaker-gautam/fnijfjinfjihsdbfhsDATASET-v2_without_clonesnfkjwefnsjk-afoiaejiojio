//Falcon2-11B DATASET v1.0 Category: Password Strength Checker ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

int num_threads;
char password[256];
int max_length = 8;

void *check_password(void *thread_id) {
    int thread_id_value = (int) thread_id;
    int min_length = 6;
    int max_uppercase = 1;
    int max_lowercase = 1;
    int max_numbers = 1;
    int max_special = 1;

    int length = strlen(password);
    int uppercase = 0;
    int lowercase = 0;
    int numbers = 0;
    int special = 0;

    for (int i = 0; i < length; i++) {
        char c = password[i];
        if (c >= 'A' && c <= 'Z') {
            uppercase++;
        } else if (c >= 'a' && c <= 'z') {
            lowercase++;
        } else if (c >= '0' && c <= '9') {
            numbers++;
        } else if (c == '_' || c == '-' || c == '.' || c == '@' || c == '$' || c == '%' || c == '*' || c == '+' || c == '=' || c == '#' || c == '&' || c == '^' || c == '~' || c == '!' || c == '"' || c == '`' || c == '{' || c == '}' || c == '[' || c == ']' || c == '\\' || c == '|' || c == '?' || c == '"' || c == '<' || c == '>') {
            special++;
        }
    }

    if (length >= min_length && uppercase >= max_uppercase && lowercase >= max_lowercase && numbers >= max_numbers && special >= max_special) {
        printf("Password strength: %d\n", thread_id_value);
    } else {
        printf("Password strength: %d\n", thread_id_value);
    }
}

int main() {
    num_threads = 4;
    strcpy(password, "passw0rd");

    pthread_t threads[num_threads];
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, check_password, (void *) i);
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}