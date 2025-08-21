//MISTRAL-7B DATASET v1.0 Category: Basic Unix-like Shell ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define PI 3.14159265358979323846

typedef struct {
    double a;
    double b;
} Complex;

Complex add_complex(Complex a, Complex b) {
    Complex c;
    c.a = a.a + b.a;
    c.b = a.b + b.b;
    return c;
}

Complex sub_complex(Complex a, Complex b) {
    Complex c;
    c.a = a.a - b.a;
    c.b = a.b - b.b;
    return c;
}

Complex mul_complex(Complex a, Complex b) {
    Complex c;
    c.a = (a.a * b.a) - (a.b * b.b);
    c.b = (a.a * b.b) + (a.b * b.a);
    return c;
}

Complex pow_complex(Complex base, int pow) {
    Complex result;
    Complex temp;
    result.a = 1;
    result.b = 0;

    for (int i = 0; i < pow; i++) {
        temp = mul_complex(result, base);
        result = temp;
    }

    return result;
}

void print_complex(Complex num) {
    printf("%.2f + %.2fi", num.a, num.b);
}

pid_t fork_process() {
    pid_t pid;

    if ((pid = fork()) < 0) {
        perror("Error: Fork failed");
        exit(EXIT_FAILURE);
    }

    return pid;
}

void child_process(Complex a, Complex b) {
    Complex c, d;

    c = add_complex(a, b);
    d = sub_complex(c, c);

    printf("Child process: %.2f + %.2fi i - %.2f - %.2fi i = %.2f + %.2fi i\n",
           c.a, c.b, c.a, c.b, d.a, d.b);

    exit(EXIT_SUCCESS);
}

void parent_process() {
    Complex a = {1.0, 2.0};
    Complex b = {3.0, 4.0};
    Complex c, d;

    pid_t pid = fork_process();

    if (pid > 0) {
        wait(NULL);
        printf("Parent process: Complex numbers added: ");
        print_complex(a);
        printf(" and ");
        print_complex(b);
        printf(" are equal to: ");

        c = add_complex(a, b);
        print_complex(c);
        printf(".\n");
    } else {
        child_process(a, b);
    }
}

int main() {
    parent_process();
    return 0;
}