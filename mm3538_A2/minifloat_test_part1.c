#include <stdint.h>
#include <stdio.h>

#include "minifloat.h"

// Utility functions

/*
 * Helper for test_print_mini
 * Formatted print for the given minifloat to help with debugging
 */
void print_mini_check(uint8_t mini) {
  printf("print(0x%02x) -> ", mini);
  print_mini(mini);
  printf("\n");
}

// Tests

/*
 * Prints test case results for print_mini
 */
void test_print_mini(void) {
  print_mini_check(0x74);
  print_mini_check(0x34);
  print_mini_check(0xcb);
  print_mini_check(0x81);

  // Add at least 4 more tests here
  print_mini_check(0x21);  
  print_mini_check(0x5a);  
  print_mini_check(0x9f);  
  print_mini_check(0x7f);  
  print_mini_check(0xff);
  print_mini_check(0x00);
  print_mini_check(0x08);
}

int main(void) {
  test_print_mini();
  return 0;
}
