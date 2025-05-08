#include "s21_additional.h"

int s21_is_less(s21_decimal a, s21_decimal b) {
  int is_less = 1;
  if (is_zero(&a) && is_zero(&b)) {
    is_less = 0;
  } else if (check_sign_dec(a) != check_sign_dec(b)) {
    is_less = check_sign_dec(a) == NEGATIVE;
  } else {
    normalize_scales(&a, &b);

    if (check_sign_dec(a) == POSITIVE) {
      is_less = compare_mantissas(a, b) == -1;
    } else {
      is_less = compare_mantissas(a, b) == 1;
    }
  }
  return is_less;
}

int s21_is_greater(s21_decimal a, s21_decimal b) {
  int is_greater = 1;
  if (is_zero(&a) && is_zero(&b)) {
    is_greater = 0;
  } else if (check_sign_dec(a) != check_sign_dec(b)) {
    is_greater = check_sign_dec(a) == POSITIVE;
  } else {
    normalize_scales(&a, &b);
    if (check_sign_dec(a) == POSITIVE) {
      is_greater = compare_mantissas(a, b) == 1;
    } else {
      is_greater = compare_mantissas(a, b) == -1;
    }
  }
  return is_greater;
}

int s21_is_less_or_equal(s21_decimal a, s21_decimal b) {
  int is_less = 1;
  if (is_zero(&a) && is_zero(&b)) {
    is_less = 1;
  } else if (check_sign_dec(a) != check_sign_dec(b)) {
    is_less = check_sign_dec(a) == 1;
  } else {
    normalize_scales(&a, &b);
    int cmp = compare_mantissas(a, b);
    if (check_sign_dec(a) == 0) {
      is_less = (cmp <= 0);
    } else {
      is_less = (cmp >= 0);
    }
  }
  return is_less;
}

int s21_is_greater_or_equal(s21_decimal a, s21_decimal b) {
  int is_greater_or_equal = 1;

  if (is_zero(&a) && is_zero(&b)) {
    is_greater_or_equal = 1;
  } else if (check_sign_dec(a) != check_sign_dec(b)) {
    is_greater_or_equal = check_sign_dec(a) == 0;
  } else {
    normalize_scales(&a, &b);
    int cmp = compare_mantissas(a, b);
    if (check_sign_dec(a) == 0) {
      is_greater_or_equal = (cmp >= 0);
    } else {
      is_greater_or_equal = (cmp <= 0);
    }
  }
  return is_greater_or_equal;
}

int s21_is_equal(s21_decimal a, s21_decimal b) {
  int is_equal;
  if (is_zero(&a) && is_zero(&b)) {
    is_equal = 1;
  } else if (check_sign_dec(a) != check_sign_dec(b)) {
    is_equal = 0;
  } else {
    normalize_scales(&a, &b);
    is_equal = compare_mantissas(a, b) == 0;
  }
  return is_equal;
}

int s21_is_not_equal(s21_decimal a, s21_decimal b) {
  return !s21_is_equal(a, b);
}

