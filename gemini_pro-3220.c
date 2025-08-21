//GEMINI-pro DATASET v1.0 Category: Movie Rating System ; Style: Donald Knuth
#include <stdio.h>
#define BYTE unsigned char
BYTE encode(char c) { return (BYTE)(c - '0'); }
BYTE decode(BYTE c) { return (BYTE)(c + '0'); }
BYTE swap(BYTE c) { return (BYTE)((c >> 4) | (c << 4)); }
BYTE mask(BYTE c) { return (BYTE)(c & 0x0F); }
BYTE shift(BYTE c) { return (BYTE)(c << 4); }
BYTE unshift(BYTE c) { return (BYTE)(c >> 4); }
BYTE cantor(BYTE c) { return (BYTE)((c * (c + 1)) >> 1); }
BYTE cantor_inverse(BYTE c) {
  BYTE s = (BYTE)(sqrt(1 + 8 * c) - 1) >> 1;
  return (BYTE)((s * (s + 1)) >> 1);
}
BYTE cantor_complement(BYTE c) {
  BYTE s = (BYTE)(sqrt(1 + 8 * c) - 1) >> 1;
  return (BYTE)((s * (s + 1) - c) >> 1);
}
void bit_reverse(BYTE *a, BYTE n) {
  BYTE i, j, t;
  for (i = 0, j = n - 1; i < j; i++, j--) {
    t = a[i];
    a[i] = a[j];
    a[j] = t;
  }
}
BYTE gray(BYTE c) { return (BYTE)((c >> 1) ^ c); }
BYTE gray_inverse(BYTE c) {
  BYTE i, t = c;
  for (i = 0; i < 4; i++) {
    t ^= (t >> i);
  }
  return t;
}
BYTE gray_complement(BYTE c) { return (BYTE)(gray(c) ^ 0x0F); }
BYTE bit_complement(BYTE c) { return (BYTE)(~c); }
BYTE bit_set(BYTE c, BYTE i) { return (BYTE)(c | (1 << i)); }
BYTE bit_unset(BYTE c, BYTE i) { return (BYTE)(c & ~(1 << i)); }
BYTE bit_toggle(BYTE c, BYTE i) { return (BYTE)(c ^ (1 << i)); }
BYTE bit_get(BYTE c, BYTE i) { return (BYTE)((c >> i) & 1); }
BYTE bit_count(BYTE c) {
  BYTE i, count = 0;
  for (i = 0; i < 8; i++) {
    count += bit_get(c, i);
  }
  return count;
}
BYTE bit_parity(BYTE c) { return (BYTE)(bit_count(c) % 2); }
void print_binary(BYTE c) {
  BYTE i;
  for (i = 7; i >= 0; i--) {
    printf("%d", bit_get(c, i));
  }
}
void print_hex(BYTE c) {
  BYTE i;
  for (i = 7; i >= 4; i--) {
    printf("%x", (c >> i) & 0x0F);
  }
  for (i = 3; i >= 0; i--) {
    printf("%x", c & 0x0F);
  }
}
int main() {
  BYTE c = 0x12;
  printf("Original: ");
  print_binary(c);
  printf("Encoded: ");
  print_binary(encode(c));
  printf("Decoded: ");
  print_binary(decode(c));
  printf("Swapped: ");
  print_binary(swap(c));
  printf("Masked: ");
  print_binary(mask(c));
  printf("Shifted: ");
  print_binary(shift(c));
  printf("Unshifted: ");
  print_binary(unshift(c));
  printf("Cantor: ");
  print_binary(cantor(c));
  printf("Cantor Inverse: ");
  print_binary(cantor_inverse(c));
  printf("Cantor Complement: ");
  print_binary(cantor_complement(c));
  printf("Bit Reversed: ");
  print_binary(c);
  bit_reverse(&c, 8);
  print_binary(c);
  printf("Gray: ");
  print_binary(gray(c));
  printf("Gray Inverse: ");
  print_binary(gray_inverse(c));
  printf("Gray Complement: ");
  print_binary(gray_complement(c));
  printf("Bit Complement: ");
  print_binary(bit_complement(c));
  printf("Bit Set: ");
  print_binary(bit_set(c, 3));
  printf("Bit Unset: ");
  print_binary(bit_unset(c, 3));
  printf("Bit Toggle: ");
  print_binary(bit_toggle(c, 3));
  printf("Bit Get: ");
  printf("%d", bit_get(c, 3));
  printf("Bit Count: ");
  printf("%d", bit_count(c));
  printf("Bit Parity: ");
  printf("%d", bit_parity(c));
  printf("Hexadecimal: ");
  print_hex(c);
  return 0;
}