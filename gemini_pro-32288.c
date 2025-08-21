//GEMINI-pro DATASET v1.0 Category: Bitwise operations ; Style: Linus Torvalds
// Linus Torvalds-style Bitwise Operations Example

// A few words from Linus on bitwise operations:
// "Bitwise operations are your friend. They are fast, they are efficient, they are elegant,
// and they can be used to solve a wide variety of problems. If you're not familiar with
// bitwise operations, I highly recommend that you learn them. They will make your life
// as a programmer much easier."

// Here are a few examples of how bitwise operations can be used:
// - Check if a number is even or odd:
//   - if (x & 1) { // x is odd } else { // x is even }

// - Check if a bit is set:
//   - if (x & (1 << n)) { // The nth bit is set }

// - Set a bit:
//   - x |= (1 << n); // Set the nth bit

// - Clear a bit:
//   - x &= ~(1 << n); // Clear the nth bit

// - Toggle a bit:
//   - x ^= (1 << n); // Toggle the nth bit

// - Get the number of set bits in a number:
//   - int count = 0;
//   - while (x) {
//     - if (x & 1) { count++; }
//     - x >>= 1;
//   }

// - Reverse the bits in a number:
//   - int reversed = 0;
//   - while (x) {
//     - reversed <<= 1;
//     - reversed |= (x & 1);
//     - x >>= 1;
//   }

// I hope these examples have given you a taste of the power of bitwise operations.
// They are a valuable tool that can be used to solve a wide variety of problems.

// Now, go forth and conquer the world of bitwise operations!

int main() {
  // Let's play around with bitwise operations.

  // First, let's check if a number is even or odd.

  int x = 17;

  if (x & 1) {
    printf("%d is odd.\n", x);
  } else {
    printf("%d is even.\n", x);
  }

  // Now, let's check if a bit is set.

  int y = 0b1011;

  if (y & (1 << 2)) {
    printf("The 3rd bit of %d is set.\n", y);
  } else {
    printf("The 3rd bit of %d is not set.\n", y);
  }

  // Let's set a bit.

  y |= (1 << 1);

  printf("After setting the 2nd bit, y is now %d.\n", y);

  // Let's clear a bit.

  y &= ~(1 << 2);

  printf("After clearing the 3rd bit, y is now %d.\n", y);

  // Let's toggle a bit.

  y ^= (1 << 0);

  printf("After toggling the 1st bit, y is now %d.\n", y);

  // Let's get the number of set bits in a number.

  int count = 0;

  while (y) {
    if (y & 1) { count++; }
    y >>= 1;
  }

  printf("The number of set bits in %d is %d.\n", y, count);

  // Let's reverse the bits in a number.

  int reversed = 0;

  while (y) {
    reversed <<= 1;
    reversed |= (y & 1);
    y >>= 1;
  }

  printf("The reverse of %d is %d.\n", y, reversed);

  return 0;
}