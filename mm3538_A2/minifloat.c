#include "minifloat.h"

// Constants to avoid magic numbers
#define EXP_SIZE (uint8_t)3
#define SIG_SIZE (uint8_t)4
#define BIAS (uint8_t)3

//declaration for helper methods
int8_t get_exp(uint8_t mini);
char get_sign(uint8_t mini);
uint8_t get_g(uint8_t mini);
int32_t get_number(uint8_t mini);
uint16_t get_significand(uint8_t mini);


// PART ONE

void print_mini(uint8_t mini) {
  char sign_sym = get_sign(mini);
  int whole_number = 0;
  int decimal = 0;
  int32_t number = get_number(mini);
  decimal = number % 1000000;
  whole_number = number / 1000000;

  // Prints the decimal of the minifloat, with exactly 6 decimal places
  printf("%c%d.%06d", sign_sym, whole_number, decimal);
}

// PART TWO

int mini_eq(uint8_t mini1, uint8_t mini2) {
  if (mini1 == mini2) {
    return 1;
  }
  uint8_t num_mask = 0b01111111;
  uint8_t num1 = num_mask & mini1;
  uint8_t num2 = num_mask & mini2;
  if (num1 == 0b00000000 && num2 == 0b00000000) {
    return 1;
  }

  return 0;
}

/*
 * Returns the minifloat result from mini1 + mini2,
 *   rounded to the nearest minifloat
 * In case of a tie, rounds *away* from zero
 *   (so 1.15625 -> 1.1875 and -1.15625 -> -1.1875)
 * If we would return 0, return exactly 0000 0000
 * 
 * ## Out-of-bounds behavior
 * Let r = mini1 + mini2 be the numerical result of the sum.
 * 
 * ### Overflow
 * Let L be the largest representable number in the minifloat format.
 * If r < -L, return -L. If r > L, return L.
 * 
 * ### Underflow
 * Let l be the smallest positive nonzero representable number in the
 * minifloat format. If r ∈ (-l, 0) or r ∈ (0, l), return 0.
 * 
 * ## Examples
 *   mini_add(00000001, 00000001) -> 00000000
 *   mini_add(00010001, 00000001) -> 00011010
 *   mini_add(10011000, 10000010) -> 10111010
 *   mini_add(00101010, 11000001) -> 10110101
 */

uint8_t mini_add(uint8_t mini1, uint8_t mini2) {
  int16_t exp1 = get_exp(mini1);
  int16_t exp2 = get_exp(mini2);

  if (exp1 == -BIAS && exp2 == -BIAS) {
    return 0x00;             
  }
  if (exp1 == -BIAS) {
    return mini2;            
  }
  if (exp2 == -BIAS) {
    return mini1;              
  }
  char sign1 = get_sign(mini1);
  char sign2 = get_sign(mini2);
  uint16_t num1 = get_significand(mini1);
  uint16_t num2 = get_significand(mini2);
  if (exp1 < exp2) {
    num2 = (uint16_t)(num2 << (exp2 - exp1));
  } else if (exp1 > exp2) {
    num1 = (uint16_t)(num1 << (exp1 - exp2));
  }
  num1 = sign1 == '-' ? (uint16_t)(-num1) : num1;
  num2 = sign2 == '-' ? (uint16_t)(-num2) : num2;
  int16_t r = (int16_t)(num1 + num2);

  if (r == 0) {
     return 0b00000000;
  }
  uint8_t r_sign = r < 0 ? 1 : 0;
  uint16_t r_mag = (uint16_t)(r_sign == 1 ? -r : r);
  int16_t result_exp = exp1 > exp2 ? exp2 : exp1;
  int16_t shift_amount;
  uint16_t remainder = 0;
  uint16_t temp = r_mag;
  uint16_t position = 0;
  while (temp > 1) {
    temp = (uint16_t)(temp >> 1);
    position = (uint16_t)(position + 1);
  }
  shift_amount = (int16_t)(position - 4);
  if (shift_amount > 0) {
    uint16_t mask = (uint16_t)((1 << shift_amount) - 1);
    remainder = (uint16_t)(mask & r_mag);
    r_mag = (uint16_t)(r_mag >> shift_amount);
  } else {
    r_mag = (uint16_t)(r_mag << (-shift_amount));
  }
  result_exp = (int16_t)(result_exp + shift_amount);

  if (shift_amount > 0) {
    uint16_t half = (uint16_t)(1 << (shift_amount - 1));
    if (remainder >= half) {
      r_mag = (uint16_t)(r_mag + 1);
    }
    uint16_t temp2 = r_mag;
    uint16_t position2 = 0;
    while (temp2 > 1) {
      temp2 = (uint16_t)(temp2 >> 1);
      position2 = (uint16_t)(position2 + 1);
    }
    if (position2 > 4) {
      r_mag = (uint16_t)(r_mag >> (position2 - 4));
      result_exp = (int16_t)(result_exp + (position2 - 4));
    }
  }
  uint16_t g_final = (uint16_t)(r_mag & 0b00001111);
  result_exp = (int16_t)(result_exp + 3);

  if (result_exp < 1) {
    return 0b00000000;
  } else if (result_exp > 7) {
    return (uint8_t)((r_sign << 7) | (0b111 << 4) | 0b1111);
  } else {
    return (uint8_t)((r_sign << 7) | (result_exp << 4) | g_final);
  }
}
uint8_t mini_mul(uint8_t mini1, uint8_t mini2) {
  // TODO
  return 0;
}

double mini_to_double(uint8_t mini) {
  uint8_t sign_mask = 0x80;
  uint8_t exponent_mask = 0x70;
  uint8_t significand_mask = 0x0f;

  uint8_t sign = (mini & sign_mask) >> 7;
  uint8_t exponent = (mini & exponent_mask) >> 4;
  uint8_t significand = mini & significand_mask;

  // In the zero case, just return 0.0
  if (exponent == 0) {
    return 0.0;
  }

  // Implicit leading 1, plus 4 significand bits as sixteenths
  double result = 1.0 + significand / 16.0;

  // Undo bias, then scale by resulting power of 2
  // Note resulting exponent could be negative, hence the two cases
  int e = (int)exponent - BIAS;
  if (e >= 0) {
    while (e > 0) {
      result *= 2.0;
      e -= 1;
    }
  } else {
    while (e < 0) {
      result /= 2.0;
      e += 1;
    }
  }

  // Apply the sign
  if (sign) {
    result = -result;
  }

  return result;
}


// helper
int8_t get_exp(uint8_t mini) {
  uint8_t e_mask = 0b01110000;
  int8_t exp = (int8_t)(((e_mask & mini) >> SIG_SIZE) - BIAS);
  return exp;
 
}

char get_sign(uint8_t mini) {
  uint8_t s_mask = 0b10000000;
  char sign_sym = (int)((s_mask & mini) >> 7) == 0 ? '+' : '-';
  return sign_sym;
}

uint8_t get_g(uint8_t mini){
  uint8_t g_mask = 0b00001111;
  uint8_t g = g_mask & mini;
  return g;
}
  

int32_t get_number(uint8_t mini) {
  int8_t exp = get_exp(mini);
  uint8_t g = get_g(mini);
  if (exp == -BIAS) {
    return 0;
  }
  int32_t number;
  if ((exp-SIG_SIZE) < 0){
    number = (16+g)*1000000 >> (-(exp-SIG_SIZE));
  }
  else {
    number = (16+g)*1000000 << (exp-SIG_SIZE);
  }
  return number;
}

uint16_t get_significand(uint8_t mini) {
  uint8_t g = get_g(mini);
  return (16+g);
}

