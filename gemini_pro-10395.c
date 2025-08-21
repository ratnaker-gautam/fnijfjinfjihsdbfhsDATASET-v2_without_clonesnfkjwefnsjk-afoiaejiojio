//GEMINI-pro DATASET v1.0 Category: Scientific Calculator Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef enum {
    ADD,
    SUB,
    MUL,
    DIV,
    POW,
    SIN,
    COS,
    TAN,
    LOG,
    EXP,
    SQRT,
    FACT
} Operation;

typedef struct {
    Operation op;
    double *args;
    int num_args;
} Command;

typedef struct {
    Command *commands;
    int num_commands;
} Calculator;

void init_calculator(Calculator *calc) {
    calc->commands = NULL;
    calc->num_commands = 0;
}

void free_calculator(Calculator *calc) {
    for (int i = 0; i < calc->num_commands; i++) {
        free(calc->commands[i].args);
    }
    free(calc->commands);
}

int add_command(Calculator *calc, Command cmd) {
    calc->commands = realloc(calc->commands, (calc->num_commands + 1) * sizeof(Command));
    if (calc->commands == NULL) {
        return -1;
    }
    calc->commands[calc->num_commands] = cmd;
    calc->num_commands++;
    return 0;
}

double execute_command(Command cmd) {
    switch (cmd.op) {
        case ADD:
            return cmd.args[0] + cmd.args[1];
        case SUB:
            return cmd.args[0] - cmd.args[1];
        case MUL:
            return cmd.args[0] * cmd.args[1];
        case DIV:
            return cmd.args[0] / cmd.args[1];
        case POW:
            return pow(cmd.args[0], cmd.args[1]);
        case SIN:
            return sin(cmd.args[0]);
        case COS:
            return cos(cmd.args[0]);
        case TAN:
            return tan(cmd.args[0]);
        case LOG:
            return log(cmd.args[0]);
        case EXP:
            return exp(cmd.args[0]);
        case SQRT:
            return sqrt(cmd.args[0]);
        case FACT:
            if (cmd.args[0] < 0) {
                return NAN;
            }
            double fact = 1;
            for (int i = 1; i <= cmd.args[0]; i++) {
                fact *= i;
            }
            return fact;
        default:
            return NAN;
    }
}

int main() {
    Calculator calc;
    init_calculator(&calc);

    Command cmd;
    cmd.op = ADD;
    cmd.args = malloc(2 * sizeof(double));
    cmd.args[0] = 1.0;
    cmd.args[1] = 2.0;
    add_command(&calc, cmd);

    cmd.op = SUB;
    cmd.args = malloc(2 * sizeof(double));
    cmd.args[0] = 3.0;
    cmd.args[1] = 4.0;
    add_command(&calc, cmd);

    cmd.op = MUL;
    cmd.args = malloc(2 * sizeof(double));
    cmd.args[0] = 5.0;
    cmd.args[1] = 6.0;
    add_command(&calc, cmd);

    cmd.op = DIV;
    cmd.args = malloc(2 * sizeof(double));
    cmd.args[0] = 7.0;
    cmd.args[1] = 8.0;
    add_command(&calc, cmd);

    cmd.op = POW;
    cmd.args = malloc(2 * sizeof(double));
    cmd.args[0] = 9.0;
    cmd.args[1] = 10.0;
    add_command(&calc, cmd);

    cmd.op = SIN;
    cmd.args = malloc(1 * sizeof(double));
    cmd.args[0] = 0.0;
    add_command(&calc, cmd);

    cmd.op = COS;
    cmd.args = malloc(1 * sizeof(double));
    cmd.args[0] = 0.0;
    add_command(&calc, cmd);

    cmd.op = TAN;
    cmd.args = malloc(1 * sizeof(double));
    cmd.args[0] = 0.0;
    add_command(&calc, cmd);

    cmd.op = LOG;
    cmd.args = malloc(1 * sizeof(double));
    cmd.args[0] = 10.0;
    add_command(&calc, cmd);

    cmd.op = EXP;
    cmd.args = malloc(1 * sizeof(double));
    cmd.args[0] = 1.0;
    add_command(&calc, cmd);

    cmd.op = SQRT;
    cmd.args = malloc(1 * sizeof(double));
    cmd.args[0] = 4.0;
    add_command(&calc, cmd);

    cmd.op = FACT;
    cmd.args = malloc(1 * sizeof(double));
    cmd.args[0] = 5.0;
    add_command(&calc, cmd);

    for (int i = 0; i < calc.num_commands; i++) {
        double result = execute_command(calc.commands[i]);
        printf("%f\n", result);
    }

    free_calculator(&calc);
    return 0;
}