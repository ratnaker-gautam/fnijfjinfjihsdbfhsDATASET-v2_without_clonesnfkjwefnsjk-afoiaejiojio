//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <assert.h>

// Knuth's MMIX registers
typedef unsigned long long reg_t;
reg_t r[32] = {0};
reg_t sp = 0;

// Knuth's MMIX instructions
#define ADD(rd, rs, rt) (r[rd] = r[rs] + r[rt])
#define SUB(rd, rs, rt) (r[rd] = r[rs] - r[rt])
#define MUL(rd, rs, rt) (r[rd] = r[rs] * r[rt])
#define DIV(rd, rs, rt) (r[rd] = r[rs] / r[rt])
#define MOD(rd, rs, rt) (r[rd] = r[rs] % r[rt])
#define AND(rd, rs, rt) (r[rd] = r[rs] & r[rt])
#define OR(rd, rs, rt) (r[rd] = r[rs] | r[rt])
#define XOR(rd, rs, rt) (r[rd] = r[rs] ^ r[rt])
#define NOT(rd, rs) (r[rd] = ~r[rs])
#define SHL(rd, rs, rt) (r[rd] = r[rs] << r[rt])
#define SHR(rd, rs, rt) (r[rd] = r[rs] >> r[rt])
#define ROL(rd, rs, rt) (r[rd] = (r[rs] << r[rt]) | (r[rs] >> (32 - r[rt])))
#define ROR(rd, rs, rt) (r[rd] = (r[rs] >> r[rt]) | (r[rs] << (32 - r[rt])))
#define JMP(addr) (sp = addr)
#define JZ(addr, rs) (sp = (r[rs] == 0) ? addr : sp + 1)
#define JNZ(addr, rs) (sp = (r[rs] != 0) ? addr : sp + 1)
#define CALL(addr) (r[sp++] = sp + 1, sp = addr)
#define RET() (sp = r[--sp])
#define IN(rd, addr) (r[rd] = *(unsigned char *)addr)
#define OUT(addr, rs) (*(unsigned char *)addr = r[rs])

// Knuth's MMIX constants
#define REG0 0
#define REG1 1
#define REG2 2
#define REG3 3
#define REG4 4
#define REG5 5
#define REG6 6
#define REG7 7
#define REG8 8
#define REG9 9
#define REG10 10
#define REG11 11
#define REG12 12
#define REG13 13
#define REG14 14
#define REG15 15
#define REG16 16
#define REG17 17
#define REG18 18
#define REG19 19
#define REG20 20
#define REG21 21
#define REG22 22
#define REG23 23
#define REG24 24
#define REG25 25
#define REG26 26
#define REG27 27
#define REG28 28
#define REG29 29
#define REG30 30
#define REG31 31

// Knuth's MMIX pseudo-instructions
#define MOV(rd, rs) (ADD(rd, rs, REG0))
#define NEG(rd, rs) (SUB(rd, REG0, rs))
#define INC(rd) (ADD(rd, rd, REG1))
#define DEC(rd) (SUB(rd, rd, REG1))
#define CMP(rs, rt) (SUB(REG0, rs, rt))
#define CMZ(rs) (CMP(rs, REG0))
#define CMNZ(rs) (CMP(REG0, rs))
#define TEST(rs) (AND(REG0, rs, rs))
#define SET(rd) (OR(rd, rd, rd))
#define CLR(rd) (AND(rd, rd, REG0))

// Mortgage calculator
int main() {
  reg_t amount, interest, years, payment;

  // Get the loan amount
  printf("Enter the loan amount: ");
  scanf("%llu", &amount);

  // Get the interest rate
  printf("Enter the interest rate (%%): ");
  scanf("%llu", &interest);

  // Get the loan term
  printf("Enter the loan term (years): ");
  scanf("%llu", &years);

  // Calculate the monthly payment
  payment = (amount * interest * pow(1 + interest, years)) / (pow(1 + interest, years) - 1);

  // Print the monthly payment
  printf("The monthly payment is: %llu\n", payment);

  return 0;
}