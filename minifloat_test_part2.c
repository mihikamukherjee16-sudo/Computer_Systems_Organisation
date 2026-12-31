#include <stdint.h>
#include <stdio.h>

#include "minifloat.h"

// Utility functions

/*
 * Helper method to return 0 if mini_eq produced the expected result
 *   Otherwise prints an error message and returns 1
 */
int eq_check(uint8_t mini1, uint8_t mini2, int expected) {
  int result = mini_eq(mini1, mini2);
  if (result == expected) {
    return 0;
  } else {
    printf("Equality between %02x and %02x: expected %d, got %d\n", mini1,
           mini2, expected, result);
    return 1;
  }
}

/*
 * Helper method to return 0 if mini_add produced the expected result
 *   Otherwise prints an error message and returns 1
 */
int add_check(uint8_t mini1, uint8_t mini2, uint8_t expected) {
  uint8_t result = mini_add(mini1, mini2);
  if (result == expected) {
    return 0;
  } else {
    printf("Adding %02x and %02x: expected %02x, got %02x\n", mini1, mini2,
           expected, result);
    return 1;
  }
}

/*
 * Helper method to return 0 if mini_mul produced the expected result
 *   Otherwise prints an error message and returns 1
 */
int mul_check(uint8_t mini1, uint8_t mini2, uint8_t expected) {
  uint8_t result = mini_mul(mini1, mini2);
  if (result == expected) {
    return 0;
  } else {
    printf("Multiplying %02x and %02x: expected %02x, got %02x\n", mini1, mini2,
           expected, result);
    return 1;
  }
}

// Tests

/*
 * Tests mini_eq
 */
int test_eq(void) {
  int errors = 0;

  errors += eq_check(0x00, 0x00, 1);
  errors += eq_check(0x00, 0x80, 1);  // +0=-0
  errors += eq_check(0x10, 0x00, 0);
  errors += eq_check(0x34, 0x34, 1);
  
  // Add at least 4 more tests here
  errors += eq_check(0x21, 0xa1, 0); 
  errors += eq_check(0x21, 0x29, 0); 
  errors += eq_check(0x40, 0xc0, 0); 
  errors += eq_check(0xba, 0xba, 0); 
  errors += eq_check(0x08, 0x00, 1); 
  errors += eq_check(0x08, 0x8f, 1); 
  errors += eq_check(0x7f, 0x7f, 1); 
  errors += eq_check(0x01, 0x02, 0);

  return errors;
}

/*
 * Tests mini_add
 */
int test_add(void) {
  int errors = 0;

  // 0 + 1.25 = 1.25 (adding 0)
  errors += add_check(0x00, 0x34, 0x34);
  // 1.25 + (-0) = 1.25 (adding -0)
  errors += add_check(0x34, 0x80, 0x34);
  // 1.0 + 1.0 = 2.0 (significand overflow)
  errors += add_check(0x30, 0x30, 0x40);
  // 1.0 + 0.5 = 1.5 (different exponents)
  errors += add_check(0x30, 0x20, 0x38);
  // -1.0 + -1.0 = -2.0 (both negative)
  errors += add_check(0xb0, 0xb0, 0xc0);
  // 1.25 + -1.25 = 0 (result is 0)
  errors += add_check(0x34, 0xb4, 0x00);
  // 1.5 + -1.25 = 0.25 (cancellation needs renormalizing)
  errors += add_check(0x38, 0xb4, 0x10);
  // 1.9375 + 1.0 = 2.9375 (rounds up to 3.0)
  errors += add_check(0x3f, 0x30, 0x48);
  // 24.0 + 24.0 = 48.0 (exceeds largest value, overflow clamps to 31.0)
  errors += add_check(0x78, 0x78, 0x7f);

  // Add at least 4 more tests here
  // Suggestions: check addition cases with different representations of 0;
  //              check more additions between negative and positive minifloats;
  //              check addition cases whose results need rounding;
  //              check underflow and overflow.
  errors += add_check(0x00, 0x80, 0x00);
  
  errors += add_check(0xb8, 0x34, 0x90);
  
  errors += add_check(0x31, 0x32, 0x42);
  
  errors += add_check(0x11, 0x93, 0x00);
  
  errors += add_check(0xf4, 0xf4, 0xff);
  
  errors += add_check(0x10, 0x10, 0x20);
  
  errors += add_check(0x34, 0xb4, 0x00);
  
  errors += add_check(0xb1, 0xb2, 0xc2);

  return errors;
}

/*
 * Tests mini_mul
 */
int test_mul(void) {
  int errors = 0;

  // 0 * 1.25 = 0
  errors += mul_check(0x00, 0x34, 0x00);
  // 1.25 * -0 = 0
  errors += mul_check(0x34, 0x80, 0x00);
  // 1.0 * 1.0 = 1.0 (identity)
  errors += mul_check(0x30, 0x30, 0x30);
  // 1.0 * 2.0 = 2.0
  errors += mul_check(0x30, 0x40, 0x40);
  // 1.5 * 1.5 = 2.25 (exact, exponent shifts by 1)
  errors += mul_check(0x38, 0x38, 0x42);
  // 1.25 * 1.25 = 1.5625 (exact)
  errors += mul_check(0x34, 0x34, 0x39);
  // -1.0 * 1.25 = -1.25 (sign handling)
  errors += mul_check(0xb0, 0x34, 0xb4);
  // -1.0 * -1.0 = 1.0 (negative * negative)
  errors += mul_check(0xb0, 0xb0, 0x30);
  // 1.9375 * 1.9375 = 3.75390625, rounds DOWN to 3.75
  errors += mul_check(0x3f, 0x3f, 0x4e);
  // 1.5625 * 1.5625 = 2.44140625, rounds UP to 2.5
  errors += mul_check(0x39, 0x39, 0x44);
  // rounding carries mantissa 0x1f->0x20, bumps exponent
  errors += mul_check(0x38, 0x35, 0x40);

  // Add at least 4 more tests here if choose two implement
  // Suggestions: check more multiplication between minifloats with different
  //              signs or same signs (negative + negative);
  //              check cases where the resulting exponent needs to be shifted.
  //              check more cases where the results should be rounded;
  //              check underflow and overflow.

  return errors;
}

int main(void) {
  int errors;
  errors = test_eq();
  printf("\n");
  printf("test_eq %s with %d errors\n", errors == 0 ? "passed" : "failed",
         errors);
  printf("\n");
  errors = test_add();
  printf("\n");
  printf("test_add %s with %d errors\n", errors == 0 ? "passed" : "failed",
         errors);
  printf("\n");
  errors = test_mul();
  printf("\n");
  printf("test_mul %s with %d errors\n", errors == 0 ? "passed" : "failed",
         errors);
  printf("\n");
}
