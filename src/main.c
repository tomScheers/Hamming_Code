#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define IS_SET(byte, index) ((byte >> (index)) & 1)

void print_hamming_code(uint16_t code);

// You pass down your 11 bit message and receive a 16 bit code
uint16_t construct_hamming_code(uint16_t message);

// This function will repair the code if necessary
// If the code was already valid it returns 0, if it had exactly one error it
// returns 1 and if it had more than or equal to 2 errors it returns 2
// If it returns 2 it means that it wasn't able to repair the code
size_t repair_hamming_code(uint16_t *code);

void scratch_disk(uint16_t *code, size_t bits_to_scratch);

int main() {
  uint16_t message = 0b01110001100;
  uint16_t code = construct_hamming_code(message);
  printf("Checking bits...\n\n");
  size_t ret = repair_hamming_code(&code);
  assert(ret == 0);
  printf("No errors detected\n");
  print_hamming_code(code);
  printf("Scratching bits...\n\n");
  scratch_disk(&code, 1);
  print_hamming_code(code);
  printf("Repairing code...\n\n");
  ret = repair_hamming_code(&code);
  assert(ret == 1);
  printf("Repaired one bit: \n");
  print_hamming_code(code);
  printf("Scratching two bits...\n\n");
  scratch_disk(&code, 2);
  print_hamming_code(code);
  printf("Error detection...\n\n");
  ret = repair_hamming_code(&code);
  if (ret == 2)
    printf("Two or more errors detected\n");
  else
   printf("You flipped the same bit twice!\n");;
  print_hamming_code(code);
  

  return 0;
}

size_t repair_hamming_code(uint16_t *code) {
  uint8_t col_one_has_error =
      (IS_SET(*code, 5) + IS_SET(*code, 9) + IS_SET(*code, 13) +
       IS_SET(*code, 3) + IS_SET(*code, 7) + IS_SET(*code, 11) +
       IS_SET(*code, 15) + IS_SET(*code, 1)) %
          2 !=
      0;
  uint8_t col_two_has_error =
      (IS_SET(*code, 2) + IS_SET(*code, 6) + IS_SET(*code, 10) +
       IS_SET(*code, 14) + IS_SET(*code, 3) + IS_SET(*code, 7) +
       IS_SET(*code, 11) + IS_SET(*code, 15)) %
          2 !=
      0;
  uint8_t row_one_has_error =
      (IS_SET(*code, 4) + IS_SET(*code, 5) + IS_SET(*code, 6) +
       IS_SET(*code, 7) + IS_SET(*code, 12) + IS_SET(*code, 13) +
       IS_SET(*code, 14) + IS_SET(*code, 15)) %
          2 !=
      0;
  uint8_t row_two_has_error =
      (IS_SET(*code, 8) + IS_SET(*code, 9) + IS_SET(*code, 10) +
       IS_SET(*code, 11) + IS_SET(*code, 12) + IS_SET(*code, 13) +
       IS_SET(*code, 14) + IS_SET(*code, 15)) %
          2 !=
      0;

  int8_t syndrome = col_one_has_error * 0b0001 + col_two_has_error * 0b0010 +
                    row_one_has_error * 0b0100 + row_two_has_error * 0b1000;

  int8_t overall_parity = 0;
  for (size_t i = 1; i < 16; ++i)
    overall_parity += IS_SET(*code, i);

  if (syndrome == 0 && overall_parity % 2 == 0)
    return 0;

  if (syndrome != 0 && overall_parity % 2 == 0)
    return 2;

  *code ^= (1 << syndrome);
  return 1;
}

uint16_t construct_hamming_code(uint16_t message) {
  uint16_t result = 0;

  if ((IS_SET(message, 0) + IS_SET(message, 1) + IS_SET(message, 4) +
       IS_SET(message, 8) + IS_SET(message, 3) + IS_SET(message, 6) +
       IS_SET(message, 10)) %
          2 !=
      0)
    result |= (1 << 1);

  if ((IS_SET(message, 0) + IS_SET(message, 2) + IS_SET(message, 3) +
       IS_SET(message, 5) + IS_SET(message, 6) + IS_SET(message, 9) +
       IS_SET(message, 10)) %
          2 !=
      0)
    result |= (1 << 2);

  if ((IS_SET(message, 1) + IS_SET(message, 2) + IS_SET(message, 3) +
       IS_SET(message, 7) + IS_SET(message, 8) + IS_SET(message, 9) +
       IS_SET(message, 10)) %
          2 !=
      0)
    result |= (1 << 4);

  if ((IS_SET(message, 4) + IS_SET(message, 5) + IS_SET(message, 6) +
       IS_SET(message, 7) + IS_SET(message, 8) + IS_SET(message, 9) +
       IS_SET(message, 10)) %
          2 !=
      0)
    result |= (1 << 8);

  for (size_t i = 0; i < 11; ++i) {
    if (IS_SET(message, i)) {
      if (i >= 4)
        result |= (1 << (i + 5));
      else if (i >= 1)
        result |= (1 << (i + 4));
      else
        result |= (1 << (i + 3));
    }
  }
  size_t sum = 0;
  for (size_t i = 1; i < 16; ++i) {
    sum += IS_SET(result, i);
  }
  if ((sum % 2) != 0)
    result |= (1 << 0);
  return result;
}

void print_hamming_code(uint16_t code) {
  for (size_t row = 0; row < 4; ++row) {
    for (size_t col = 0; col < 4; ++col) {
      if (IS_SET(code, 4 * row + col))
        putchar('1');
      else
        putchar('0');
      putchar(' ');
    }
    putchar('\n');
  }
}

void scratch_disk(uint16_t *code, size_t bits_to_scratch) {
  if (bits_to_scratch > 2)
    printf("No guaranteed detection for flipping more than two bits, program might do something unexpected.\n");
  srand(time(NULL));
  for (size_t i = 0; i < bits_to_scratch; ++i) {
    int r = rand() % 16;
    *code ^= (1 << r);
  }
}
