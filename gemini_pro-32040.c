//GEMINI-pro DATASET v1.0 Category: Arithmetic ; Style: Alan Turing
// A Turing machine is a theoretical model of computation that describes an abstract machine that can be used to simulate any computer algorithm.
// The machine consists of a tape of infinite length, divided into cells, each of which can hold a single symbol.
// The machine has a head that can read and write symbols on the tape, and a finite set of states.
// The machine operates by reading the symbol in the cell under the head, and then transitioning to a new state and writing a new symbol on the tape.
// This process is repeated until the machine halts.

#include <stdio.h>
#include <stdlib.h>

// The Turing machine's tape is represented as an array of characters.
char tape[1000];

// The Turing machine's head is represented as an index into the tape array.
int head = 0;

// The Turing machine's state is represented as an integer.
int state = 0;

// The Turing machine's transition table is represented as an array of arrays.
// Each row of the transition table represents a state, and each column represents a symbol on the tape.
// The value in each cell of the transition table is a triple (new_state, new_symbol, move), where:
//   - new_state is the new state to transition to
//   - new_symbol is the new symbol to write on the tape
//   - move is the direction to move the head (either -1 for left or 1 for right)
int transition_table[10][10] = {
  // State 0
  { 1, '0', 1 }, // If the head is in state 0 and reads a 0, transition to state 1, write a 0, and move the head right.
  { 2, '1', -1 }, // If the head is in state 0 and reads a 1, transition to state 2, write a 1, and move the head left.

  // State 1
  { 1, '0', 1 }, // If the head is in state 1 and reads a 0, transition to state 1, write a 0, and move the head right.
  { 3, '1', 1 }, // If the head is in state 1 and reads a 1, transition to state 3, write a 1, and move the head right.

  // State 2
  { 2, '0', -1 }, // If the head is in state 2 and reads a 0, transition to state 2, write a 0, and move the head left.
  { 4, '1', -1 }, // If the head is in state 2 and reads a 1, transition to state 4, write a 1, and move the head left.

  // State 3
  { 3, '0', 1 }, // If the head is in state 3 and reads a 0, transition to state 3, write a 0, and move the head right.
  { 5, '1', -1 }, // If the head is in state 3 and reads a 1, transition to state 5, write a 1, and move the head left.

  // State 4
  { 4, '0', -1 }, // If the head is in state 4 and reads a 0, transition to state 4, write a 0, and move the head left.
  { 0, '1', 1 }, // If the head is in state 4 and reads a 1, transition to state 0, write a 1, and move the head right.

  // State 5
  { 5, '0', -1 }, // If the head is in state 5 and reads a 0, transition to state 5, write a 0, and move the head left.
  { 6, '1', 1 }, // If the head is in state 5 and reads a 1, transition to state 6, write a 1, and move the head right.

  // State 6
  { 6, '0', 1 }, // If the head is in state 6 and reads a 0, transition to state 6, write a 0, and move the head right.
  { 7, '1', -1 }, // If the head is in state 6 and reads a 1, transition to state 7, write a 1, and move the head left.

  // State 7
  { 7, '0', 1 }, // If the head is in state 7 and reads a 0, transition to state 7, write a 0, and move the head right.
  { 8, '1', -1 }, // If the head is in state 7 and reads a 1, transition to state 8, write a 1, and move the head left.

  // State 8
  { 8, '0', 1 }, // If the head is in state 8 and reads a 0, transition to state 8, write a 0, and move the head right.
  { 0, '1', -1 }, // If the head is in state 8 and reads a 1, transition to state 0, write a 1, and move the head left.
};

// The Turing machine's main loop.
int main() {
  // Initialize the tape with a string of 0s.
  for (int i = 0; i < 1000; i++) {
    tape[i] = '0';
  }

  // Run the Turing machine until it halts.
  while (1) {
    // Read the symbol under the head.
    char symbol = tape[head];

    // Get the transition for the current state and symbol.
    int new_state, new_symbol, move;
    new_state = transition_table[state][symbol - '0'];
    new_symbol = new_state / 10;
    move = new_state % 10;

    // Update the state, symbol, and head position.
    state = new_state / 10;
    tape[head] = new_symbol;
    head += move;

    // Check if the machine has halted.
    if (state == 0) {
      break;
    }
  }

  // Print the contents of the tape.
  for (int i = 0; i < 1000; i++) {
    printf("%c", tape[i]);
  }

  return 0;
}