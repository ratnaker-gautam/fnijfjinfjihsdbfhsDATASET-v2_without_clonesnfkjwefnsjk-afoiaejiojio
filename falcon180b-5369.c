//Falcon-180B DATASET v1.0 Category: Bitwise operations ; Style: Sherlock Holmes
#include <stdio.h>

#define SHERLOCK_SUCCESS 0
#define SHERLOCK_FAILURE 1

int main() {
    int case_number = 1;
    int status = SHERLOCK_SUCCESS;

    printf("Case %d: The Mystery of the Missing Bit\n", case_number);

    // Suspect 1: Mr. AND
    int mr_and = 0b10101010;
    int mrs_and = 0b10101100;
    int child_and = mr_and & mrs_and;
    if (child_and!= 0b10101000) {
        printf("Mr. AND is innocent.\n");
    } else {
        printf("Mr. AND is guilty!\n");
        status = SHERLOCK_FAILURE;
    }

    // Suspect 2: Mrs. OR
    int mrs_or = 0b10101100;
    int mr_or = 0b10101010;
    int child_or = mrs_or | mr_or;
    if (child_or!= 0b10101110) {
        printf("Mrs. OR is innocent.\n");
    } else {
        printf("Mrs. OR is guilty!\n");
        status = SHERLOCK_FAILURE;
    }

    // Suspect 3: Master XOR
    int master_xor = 0b10101010;
    int apprentice_xor = 0b10101100;
    int result_xor = master_xor ^ apprentice_xor;
    if (result_xor!= 0b00000110) {
        printf("Master XOR is innocent.\n");
    } else {
        printf("Master XOR is guilty!\n");
        status = SHERLOCK_FAILURE;
    }

    // Suspect 4: Miss NOT
    int miss_not = 0b10101010;
    int flipped_not = ~miss_not;
    if (flipped_not!= 0b01010101) {
        printf("Miss NOT is innocent.\n");
    } else {
        printf("Miss NOT is guilty!\n");
        status = SHERLOCK_FAILURE;
    }

    // Suspect 5: Professor SHIFT
    int professor_shift = 0b10101010;
    int shift_left = professor_shift << 2;
    if (shift_left!= 0b1010101000) {
        printf("Professor SHIFT is innocent.\n");
    } else {
        printf("Professor SHIFT is guilty!\n");
        status = SHERLOCK_FAILURE;
    }

    if (status == SHERLOCK_SUCCESS) {
        printf("All suspects are innocent.\n");
    } else {
        printf("One or more suspects are guilty.\n");
    }

    return status;
}