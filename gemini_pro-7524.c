//GEMINI-pro DATASET v1.0 Category: Text to Morse code conversion ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10

typedef struct {
    char *text;
    char *morse;
    int length;
} conversion_data;

void *convert_text_to_morse(void *arg) {
    conversion_data *data = (conversion_data *)arg;

    for (int i = 0; i < data->length; i++) {
        char c = data->text[i];
        char *morse_code;

        switch (c) {
            case 'A':
                morse_code = ".-";
                break;
            case 'B':
                morse_code = "-...";
                break;
            case 'C':
                morse_code = "-.-.";
                break;
            case 'D':
                morse_code = "-..";
                break;
            case 'E':
                morse_code = ".";
                break;
            case 'F':
                morse_code = "..-.";
                break;
            case 'G':
                morse_code = "--.";
                break;
            case 'H':
                morse_code = "....";
                break;
            case 'I':
                morse_code = "..";
                break;
            case 'J':
                morse_code = ".---";
                break;
            case 'K':
                morse_code = "-.-";
                break;
            case 'L':
                morse_code = ".-..";
                break;
            case 'M':
                morse_code = "--";
                break;
            case 'N':
                morse_code = "-.";
                break;
            case 'O':
                morse_code = "---";
                break;
            case 'P':
                morse_code = ".--.";
                break;
            case 'Q':
                morse_code = "--.-";
                break;
            case 'R':
                morse_code = ".-.";
                break;
            case 'S':
                morse_code = "...";
                break;
            case 'T':
                morse_code = "-";
                break;
            case 'U':
                morse_code = "..-";
                break;
            case 'V':
                morse_code = "...-";
                break;
            case 'W':
                morse_code = ".--";
                break;
            case 'X':
                morse_code = "-..-";
                break;
            case 'Y':
                morse_code = "-.--";
                break;
            case 'Z':
                morse_code = "--..";
                break;
            case '0':
                morse_code = "-----";
                break;
            case '1':
                morse_code = ".----";
                break;
            case '2':
                morse_code = "..---";
                break;
            case '3':
                morse_code = "...--";
                break;
            case '4':
                morse_code = "....-";
                break;
            case '5':
                morse_code = ".....";
                break;
            case '6':
                morse_code = "-....";
                break;
            case '7':
                morse_code = "--...";
                break;
            case '8':
                morse_code = "---..";
                break;
            case '9':
                morse_code = "----.";
                break;
            case ' ':
                morse_code = " ";
                break;
            default:
                morse_code = "";
                break;
        }

        strcat(data->morse, morse_code);
    }

    return NULL;
}

int main() {
    char text[] = "HELLO WORLD";
    int length = strlen(text);

    conversion_data data;
    data.text = text;
    data.morse = malloc(length * 5);
    data.length = length;

    pthread_t threads[MAX_THREADS];

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_create(&threads[i], NULL, convert_text_to_morse, &data);
    }

    for (int i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("%s\n", data.morse);

    free(data.morse);

    return 0;
}