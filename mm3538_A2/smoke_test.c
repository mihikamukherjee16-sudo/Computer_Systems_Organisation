#include "minifloat.h"

int main(void) {
  // part 1
  print_mini(56);  // +1.5000000
  printf("\n");
  print_mini(184);  // -1.5000000
  printf("\n");

  // part 2
  printf("%d\n", mini_eq(100, 104));  // eq(01100100, 01101000) = 0
  printf("%d\n", mini_eq(100, 88));   // eq(01100100, 01011000) = 0

#ifdef TEST_ADD
  // Add two equal minifloats: mini_add(00010000, 00010000) =
  // 00100000
  printf("%u\n", mini_add(16, 16));
  // Add two minifloats with different exponents: mini_add(10011000, 10000010) =
  // 10111010
  printf("%u\n", mini_add(152, 130));
#endif

#ifdef TEST_MUL
  // Multiplication of 1.5 and 3.5: mini_mul(00111000, 01001100) =
  // 01010101
  printf("%u\n", mini_mul(56, 76));
  // Multiplication of 31 and 0.25: mini_mul(01111111, 00010000) = 95
  // 01011111
  printf("%u\n", mini_mul(127, 16));
#endif

  return 0;
}