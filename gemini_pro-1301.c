//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Knuth's MIX computer
#define MEMSIZE 10000
#define MAXLINES 300
#define MAXLEN 100

typedef struct {
    int reg[10];
    int ip;
    int sp;
    int ac;
    int ir;
} CPU;

typedef struct {
    char *label;
    int address;
} Label;

CPU cpu;
int memory[MEMSIZE];
Label labels[MAXLINES];
char lines[MAXLINES][MAXLEN];
int linecount;

void initcpu() {
    memset(&cpu, 0, sizeof(cpu));
    cpu.ac = 0;
    cpu.ir = 0;
    cpu.ip = 0;
    cpu.sp = MEMSIZE - 1;
}

void initmemory() {
    memset(memory, 0, sizeof(memory));
}

void initlabels() {
    memset(labels, 0, sizeof(labels));
}

void initlines() {
    memset(lines, 0, sizeof(lines));
}

int loadprogram(char *filename) {
    FILE *fp;
    int i, j;
    char *line, *label, *inst;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        return -1;
    }

    linecount = 0;
    while (fgets(lines[linecount], MAXLEN, fp) != NULL) {
        linecount++;
    }
    fclose(fp);

    for (i = 0; i < linecount; i++) {
        line = lines[i];
        label = strtok(line, ":");
        inst = strtok(NULL, ":");
        if (label != NULL) {
            labels[i].label = strdup(label);
            labels[i].address = i;
        }
        inst = strtok(NULL, ":");
        if (inst != NULL) {
            memory[i] = atoi(inst);
        }
    }

    return 0;
}

int getlabeladdress(char *label) {
    int i;

    for (i = 0; i < linecount; i++) {
        if (labels[i].label != NULL && strcmp(labels[i].label, label) == 0) {
            return labels[i].address;
        }
    }

    return -1;
}

void runprogram() {
    int opcode, arg1, arg2, arg3;

    while (cpu.ip < linecount) {
        cpu.ir = memory[cpu.ip];

        opcode = cpu.ir >> 24;
        arg1 = (cpu.ir >> 16) & 0xff;
        arg2 = (cpu.ir >> 8) & 0xff;
        arg3 = cpu.ir & 0xff;

        switch (opcode) {
            case 0: // LDA
                cpu.ac = memory[arg1];
                cpu.ip++;
                break;
            case 1: // ADD
                cpu.ac += memory[arg1];
                cpu.ip++;
                break;
            case 2: // SUB
                cpu.ac -= memory[arg1];
                cpu.ip++;
                break;
            case 3: // JZ
                if (cpu.ac == 0) {
                    cpu.ip = arg1;
                } else {
                    cpu.ip++;
                }
                break;
            case 4: // JNZ
                if (cpu.ac != 0) {
                    cpu.ip = arg1;
                } else {
                    cpu.ip++;
                }
                break;
            case 5: // HLT
                cpu.ip = linecount;
                break;
        }
    }
}

int main(int argc, char **argv) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
        return -1;
    }

    initcpu();
    initmemory();
    initlabels();
    initlines();

    if (loadprogram(argv[1]) != 0) {
        fprintf(stderr, "Error loading program\n");
        return -1;
    }

    runprogram();

    return 0;
}