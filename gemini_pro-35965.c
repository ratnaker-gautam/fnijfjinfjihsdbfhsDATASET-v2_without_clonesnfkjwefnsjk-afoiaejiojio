//GEMINI-pro DATASET v1.0 Category: Mortgage Calculator ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <assert.h>
#include <limits.h>
#include <float.h>
#include <stdbool.h>
#include <inttypes.h>
#include <stddef.h>
#include <stdint.h>
#include <inttypes.h>
#include <errno.h>

#ifdef __WIN64__
#include <windows.h>
#endif

#define ASSERT(COND, MSG)  if (!(COND)) { fprintf(stderr, "Assertion failed: %s\n", (MSG)); exit(-1); }

typedef int8_t s8;
typedef uint8_t u8;
typedef int16_t s16;
typedef uint16_t u16;
typedef int32_t s32;
typedef uint32_t u32;
typedef int64_t s64;
typedef uint64_t u64;

static u8 g_isInitialized = 0;
static s64 g_principal = 0;
static u64 g_term = 0;
static s64 g_interestRate = 0;

void initMortgageCalculator(s64 principal, u64 term, s64 interestRate) {
  g_isInitialized = !!(principal > 0) && !!(term > 0) && !!(interestRate > 0);
  g_principal = principal;
  g_term = term;
  g_interestRate = interestRate;
}

s64 calculateMonthlyPayment() {
  if (!g_isInitialized) {
    ASSERT(0, "Mortgage Calculator is not initialized");
  }
  double monthlyInterestRate = (double)g_interestRate / 100.0 / 12.0;
  double denominator = (1.0 - pow(1.0 + monthlyInterestRate, -g_term));
  s64 monthlyPayment = round((double)g_principal * monthlyInterestRate / denominator);
  return monthlyPayment;
}

int main() {
  s64 principal = 200000;
  u64 term = 30 * 12;  // 30 years
  s64 interestRate = 4;

  initMortgageCalculator(principal, term, interestRate);
  s64 monthlyPayment = calculateMonthlyPayment();

  printf("Monthly payment: %" PRId64 "\n", monthlyPayment);

  return 0;
}