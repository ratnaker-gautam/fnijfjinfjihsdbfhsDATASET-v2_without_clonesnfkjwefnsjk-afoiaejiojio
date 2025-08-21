//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

typedef struct _TuringMachine {
    int state;
    char *tape;
    int head;
} TuringMachine;

void *turing_thread(void *arg) {
    TuringMachine *tm = (TuringMachine *)arg;

    while (tm->state != -1) {
        switch (tm->state) {
            case 0:
                if (tm->tape[tm->head] == '0') {
                    tm->state = 1;
                    tm->head++;
                } else {
                    tm->state = 2;
                    tm->head--;
                }
                break;
            case 1:
                if (tm->tape[tm->head] == '0') {
                    tm->state = 1;
                    tm->head++;
                } else {
                    tm->state = 3;
                    tm->head--;
                }
                break;
            case 2:
                if (tm->tape[tm->head] == '1') {
                    tm->state = 2;
                    tm->head--;
                } else {
                    tm->state = 0;
                    tm->head++;
                }
                break;
            case 3:
                if (tm->tape[tm->head] == '1') {
                    tm->state = 3;
                    tm->head--;
                } else {
                    tm->state = 1;
                    tm->head++;
                }
                break;
        }
    }

    return NULL;
}

int main() {
    TuringMachine tm;
    tm.state = 0;
    tm.tape = "010011010";
    tm.head = 0;

    pthread_t thread;
    pthread_create(&thread, NULL, turing_thread, &tm);

    pthread_join(thread, NULL);

    printf("The Turing machine halted in state %d.\n", tm.state);

    return 0;
}