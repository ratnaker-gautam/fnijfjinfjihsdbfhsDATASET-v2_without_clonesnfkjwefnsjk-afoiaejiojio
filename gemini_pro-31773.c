//GEMINI-pro DATASET v1.0 Category: Public-Key Algorithm Implementation ; Style: Ken Thompson
#define __STDC_FORMAT_MACROS
#include <inttypes.h>
#include <limits.h>
#include <stdlib.h>
#include <stdio.h>

typedef uint64_t uint64;
typedef int64_t  int64;

uint64 sqrt64(uint64 x) {
  uint64 r = x;
  uint64 d = 1 << 63;  // 2^63
  while(d >= 3) {
    if(r * r > x) {r -= d;}
    d >>= 1;
  }
  while(r * r < x) {r++;}
  return r - (r * r != x);
}

int main(void) {
  uint64 p = 0x10001;  // prime
  uint64 q = 0x10007;  // prime
  uint64 n = p * q;
  uint64 o = (p - 1) * (q - 1);
  uint64 e = 3;
  uint64 d = 1;
  while((d * e) % o != 1) {d++;}
  uint64 m = 12345;
  uint64 c = m;
  for(uint64 i = 1; i < e; i++) {c *= m;}
  c %= n;
  uint64 m2 = c;
  for(uint64 i = 1; i < d; i++) {m2 *= c;}
  m2 %= n;
  if(m == m2) {
    printf("Success: m == m2\n");
  } else {
    printf("Fail: m != m2\n");
  }
  uint64 n2 = p * p * p;  // 3 primes
  uint64 o2 = (p - 1) * (p - 1) * (p - 1);  // 3 primes
  uint64 m3 = 54321;
  uint64 c3 = m3;
  for(uint64 i = 1; i < e; i++) {c3 *= m3;}
  c3 %= n2;
  uint64 m4 = c3;
  for(uint64 i = 1; i < d; i++) {m4 *= c3;}
  m4 %= n2;
  if(m3 == m4) {
    printf("Success: m == m2\n");
  } else {
    printf("Fail: m != m2\n");
  }
  uint64 p3 = 5 * 5 * 5;  // 3 primes
  uint64 n3 = p3 * p3 * p3;  // 9 primes
  uint64 m5 = 654321;
  uint64 c5 = m5;
  for(uint64 i = 1; i < e; i++) {c5 *= m5;}
  c5 %= n3;
  uint64 m6 = c5;
  for(uint64 i = 1; i < d; i++) {m6 *= c5;}
  m6 %= n3;
  if(m5 == m6) {
    printf("Success: m == m2\n");
  } else {
    printf("Fail: m != m2\n");
  }
  return 0;
}