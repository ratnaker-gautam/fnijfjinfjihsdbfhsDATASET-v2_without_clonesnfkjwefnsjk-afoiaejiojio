//MISTRAL-7B DATASET v1.0 Category: Temperature Converter ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

typedef struct { char op; double value; } FP;

void turing_machine(FP *tape, int *head, int len) {
    int i;
    for (i = 0; i < len; i++) {
        switch (tape[i].op) {
            case 'R':
                if (head > 0) head--;
                break;
            case 'L':
                if (head < len - 1) head++;
                break;
            case '+':
                if (head == i) tape[i].value += tape[i + 1].value;
                break;
            case '-':
                if (head == i) tape[i].value -= tape[i + 1].value;
                break;
            case '>':
                if (head == i) head++;
                break;
            case '<':
                if (head == i) head--;
                break;
            case 'I':
                if (head == i) scanf("%lf", &tape[i].value);
                break;
            case 'O':
                if (head == i) printf("%.2f\n", tape[i].value);
                break;
            case 'E':
                if (head == i && tape[i].value == 0) exit(0);
                break;
        }
    }
}

int main() {
    int head = 0;
    FP tape[20] = {
        {'I', 36.5}, {'C', 1.8}, {'+'}, {'*'}, {'C', 32.0}, {'-'}, {'O'}, {'E'}
    };

    turing_machine(tape, &head, sizeof(tape) / sizeof(FP));

    return 0;
}