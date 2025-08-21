//GEMINI-pro DATASET v1.0 Category: Classical Circuit Simulator ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define RND_MAX 32767
#define NUM_REGS 16
#define NUM_INSNS 16
#define NUM_TICKS 1024

// Register File
int regs[NUM_REGS];

// Instruction Memory
int insns[NUM_INSNS];

// Clock Ticks
int ticks = 0;

// Instruction Set
#define INS_HLT 0x00
#define INS_ADD 0x01
#define INS_SUB 0x02
#define INS_AND 0x03
#define INS_OR  0x04
#define INS_XOR 0x05
#define INS_SHL 0x06
#define INS_SHR 0x07
#define INS_LDI 0x08
#define INS_LD  0x09
#define INS_ST  0x0A
#define INS_JMP 0x0B
#define INS_JEQ 0x0C
#define INS_JNE 0x0D
#define INS_JLT 0x0E
#define INS_JLE 0x0F

// Execute an instruction
void execute(int insn) {
  int opcode = insn & 0xF;
  int reg1 = (insn >> 4) & 0xF;
  int reg2 = (insn >> 8) & 0xF;
  int imm = insn >> 12;

  switch (opcode) {
    case INS_HLT:
      break;
    case INS_ADD:
      regs[reg1] += regs[reg2];
      break;
    case INS_SUB:
      regs[reg1] -= regs[reg2];
      break;
    case INS_AND:
      regs[reg1] &= regs[reg2];
      break;
    case INS_OR:
      regs[reg1] |= regs[reg2];
      break;
    case INS_XOR:
      regs[reg1] ^= regs[reg2];
      break;
    case INS_SHL:
      regs[reg1] <<= imm;
      break;
    case INS_SHR:
      regs[reg1] >>= imm;
      break;
    case INS_LDI:
      regs[reg1] = imm;
      break;
    case INS_LD:
      regs[reg1] = regs[reg2] + imm;
      break;
    case INS_ST:
      regs[regs[reg2] + imm] = regs[reg1];
      break;
    case INS_JMP:
      ticks = imm;
      break;
    case INS_JEQ:
      if (regs[reg1] == regs[reg2]) {
        ticks = imm;
      }
      break;
    case INS_JNE:
      if (regs[reg1] != regs[reg2]) {
        ticks = imm;
      }
      break;
    case INS_JLT:
      if (regs[reg1] < regs[reg2]) {
        ticks = imm;
      }
      break;
    case INS_JLE:
      if (regs[reg1] <= regs[reg2]) {
        ticks = imm;
      }
      break;
  }
}

// Fetch an instruction
int fetch() {
  return insns[ticks];
}

// Decode an instruction
int decode(int insn) {
  return insn & 0xF;
}

// Run the simulator
void run() {
  while (ticks < NUM_TICKS) {
    int insn = fetch();
    execute(insn);
    ticks++;
  }
}

// Initialize the simulator
void init() {
  srand(time(NULL));

  // Initialize register file
  for (int i = 0; i < NUM_REGS; i++) {
    regs[i] = rand() % RND_MAX;
  }

  // Initialize instruction memory
  for (int i = 0; i < NUM_INSNS; i++) {
    insns[i] = rand() % RND_MAX;
  }
}

// Print the register file
void print_regs() {
  printf("Registers:\n");
  for (int i = 0; i < NUM_REGS; i++) {
    printf("R%02d: %04X\n", i, regs[i]);
  }
}

// Print the instruction memory
void print_insns() {
  printf("Instructions:\n");
  for (int i = 0; i < NUM_INSNS; i++) {
    printf("%04X: %04X\n", i, insns[i]);
  }
}

// Main function
int main() {
  init();
  run();
  print_regs();
  print_insns();
  return 0;
}