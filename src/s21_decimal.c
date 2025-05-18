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

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int err_flag = 0;
  int scale_value_1 = check_scale_dec(&value_1);
  int scale_value_2 = check_scale_dec(&value_2);

  if ((result == NULL) || (scale_value_1 > 28) || (scale_value_2 > 28))
    err_flag = S21_ERR_INVALID_ARG;
  else {
    s21_big_decimal value_a_big = {0};
    s21_big_decimal value_b_big = {0};
    s21_big_decimal result_big = {0};
    convert_dec_to_big_dec(&value_1, &value_a_big);
    convert_dec_to_big_dec(&value_2, &value_b_big);
    int sign_a = check_sign_big_dec(value_a_big);
    int sign_b = check_sign_big_dec(value_b_big);
    modulus_big_dec(&value_a_big);
    modulus_big_dec(&value_b_big);
    common_scale_big_dec(&value_a_big, &value_b_big);
    int scale = check_scale_big_dec(&value_a_big);
    int modulus_comparison = compare_modulus_big_dec(value_a_big, value_b_big);
    if (sign_a == sign_b) {
      sum_modulus_big_dec(value_a_big, value_b_big, &result_big);
      set_sign_big_dec(&result_big, sign_a);
      set_scale_big_dec(&result_big, scale);
    } else {
      if (modulus_comparison >= 0) {
        subtract_modulus_big_dec(value_a_big, value_b_big, &result_big);
        set_sign_big_dec(&result_big, sign_a);
        set_scale_big_dec(&result_big, scale);
      } else {
        subtract_modulus_big_dec(value_b_big, value_a_big, &result_big);
        set_sign_big_dec(&result_big, sign_b);
        set_scale_big_dec(&result_big, scale);
      }
    }
    err_flag = convert_big_dec_to_dec(&result_big, result);
  }
  return err_flag;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int err_flag = 0;
  int scale_value_1 = check_scale_dec(&value_1);
  int scale_value_2 = check_scale_dec(&value_2);

  if ((result == NULL) || (scale_value_1 > 28) || (scale_value_2 > 28))
    err_flag = S21_ERR_INVALID_ARG;
  else {
    s21_big_decimal value_a_big = {0};
    s21_big_decimal value_b_big = {0};
    s21_big_decimal result_big = {0};
    convert_dec_to_big_dec(&value_1, &value_a_big);
    convert_dec_to_big_dec(&value_2, &value_b_big);
    int sign_a = check_sign_big_dec(value_a_big);
    int sign_b = check_sign_big_dec(value_b_big);
    modulus_big_dec(&value_a_big);
    modulus_big_dec(&value_b_big);
    common_scale_big_dec(&value_a_big, &value_b_big);
    int scale = check_scale_big_dec(&value_a_big);
    int modulus_comparison = compare_modulus_big_dec(value_a_big, value_b_big);
    if (sign_a != sign_b) {
      sum_modulus_big_dec(value_a_big, value_b_big, &result_big);
      set_sign_big_dec(&result_big, sign_a);
      set_scale_big_dec(&result_big, scale);
    } else {
      if (modulus_comparison >= 0) {
        subtract_modulus_big_dec(value_a_big, value_b_big, &result_big);
        set_sign_big_dec(&result_big, sign_a);
        set_scale_big_dec(&result_big, scale);
      } else {
        subtract_modulus_big_dec(value_b_big, value_a_big, &result_big);
        set_sign_big_dec(&result_big, !sign_a);
        set_scale_big_dec(&result_big, scale);
      }
    }
    err_flag = convert_big_dec_to_dec(&result_big, result);
  }
  return err_flag;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int err_flag = 0;
  int scale_value_1 = check_scale_dec(&value_1);
  int scale_value_2 = check_scale_dec(&value_2);

  if ((result == NULL) || (scale_value_1 > 28) || (scale_value_2 > 28))
    err_flag = S21_ERR_INVALID_ARG;
  else {
    s21_big_decimal temp_result = {{0}};
    mul_dec_mantissa(value_1, value_2, &temp_result);
    set_scale_big_dec(&temp_result,
                      check_scale_dec(&value_1) + check_scale_dec(&value_2));
    set_sign_big_dec(&temp_result,
                     check_sign_dec(value_1) != check_sign_dec(value_2));
    err_flag = convert_big_dec_to_dec(&temp_result, result);
  }
  return err_flag;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal* result) {
  int err_flag = 0;

  int scale_value_1 = check_scale_dec(&value_1);
  int scale_value_2 = check_scale_dec(&value_2);

  if ((result == NULL) || (scale_value_1 > 28) || (scale_value_2 > 28))
    err_flag = S21_ERR_INVALID_ARG;
  else if (is_zero(&value_2))
    err_flag = S21_ERR_DIVISION_BY_ZERO;
  else {
    unsigned int quotient[7] = {0};
    unsigned int remainder[7] = {0};
    s21_big_decimal quotient_big_dec = {0};
    unsigned int value_1_big_mantissa[7] = {
        value_1.bits[0], value_1.bits[1], value_1.bits[2], 0, 0, 0, 0};
    unsigned int value_2_big_mantissa[7] = {
        value_2.bits[0], value_2.bits[1], value_2.bits[2], 0, 0, 0, 0};
    for (int i = 0; i < 4; i++) result->bits[i] = 0;
    multiply_big_dec_mantissa_by_10n(value_1_big_mantissa, 38);
    divide_big_dec_mantissa(value_1_big_mantissa, value_2_big_mantissa,
                            quotient, remainder);
    if (check_sign_dec(value_1) != check_sign_dec(value_2))
      set_sign_big_dec(&quotient_big_dec, 1);
    set_scale_big_dec(&quotient_big_dec, 38 + scale_value_1 - scale_value_2);
    for (int i = 0; i < 7; i++) quotient_big_dec.bits[i] = quotient[i];
    err_flag = convert_big_dec_to_dec(&quotient_big_dec, result);
  }
  return err_flag;
}

int s21_floor(s21_decimal value, s21_decimal* result) {
  if (!result) return ERROR;
  int scale = check_scale_dec(&value);
  if (scale > 28) return ERROR;

  int exit = 0;
  *result = value;
  int sign = check_sign_dec(value);

  if (scale == 0) {
  } else if (is_zero(&value))
    set_scale_dec(result, 0);
  else if (!sign) {
    while (scale > 0) {
      s21_div_by_10(result);
      scale--;
    }
    set_scale_dec(result, 0);
  } else {
    s21_decimal one = {{1, 0, 0, 0}};
    s21_decimal tmp = value;
    int original_sign = sign;
    while (scale > 0 && exit == 0) {
      s21_div_by_10(&tmp);
      scale--;
      if (is_zero(&tmp)) {
        set_sign_dec(&one, original_sign);
        *result = one;
        set_scale_dec(result, 0);
        exit = 1;
      }
    }
    if (!exit) {
      set_scale_dec(&tmp, 0);
      set_sign_dec(&tmp, original_sign);
      if (s21_is_not_equal(tmp, value)) {
        s21_sub(tmp, one, result);
      } else {
        *result = tmp;
      }
    }
  }
  return SUCCESS;
}

int s21_round(s21_decimal value, s21_decimal* result) {
  if (!result || check_scale_dec(&value) > 28) return ERROR;

  s21_decimal half = {{5, 0, 0, 0}};
  set_scale_dec(&half, 1);

  s21_decimal truncated = {0};
  s21_truncate(value, &truncated);

  s21_decimal fractional = {0};
  s21_sub(value, truncated, &fractional);

  int sign = check_sign_dec(value);
  s21_abs(fractional, &fractional);

  int cmp_res = s21_is_less(half, fractional);

  if (cmp_res || s21_is_equal(fractional, half)) {
    s21_decimal one = {{1, 0, 0, 0}};
    if (sign) {
      s21_sub(truncated, one, result);
    } else {
      s21_add(truncated, one, result);
    }
  } else {
    *result = truncated;
  }

  set_scale_dec(result, 0);
  set_sign_dec(result, sign);

  return SUCCESS;
}

int s21_truncate(s21_decimal value, s21_decimal* result) {
  if (!result) return ERROR;
  int scale = check_scale_dec(&value);
  if (scale > 28) return ERROR;

  *result = value;

  while (scale-- > 0) {
    s21_div_by_10(result);
  }

  set_scale_dec(result, 0);
  return SUCCESS;
}

int s21_negate(s21_decimal value, s21_decimal* result) {
  if (!result) return ERROR;
  int scale_error = check_scale_dec(&value);
  if (scale_error > 28) return ERROR;

  *result = value;
  set_sign_dec(result, !check_sign_dec(value));

  return SUCCESS;
}

int s21_from_int_to_decimal(int src, s21_decimal* dst) {
  if (dst == NULL) return ERROR;

  int sign = 0;
  dst->bits[0] = 0;
  dst->bits[1] = 0;
  dst->bits[2] = 0;
  dst->bits[3] = 0;

  if (src < 0) {
    sign = 1;
  } else {
    sign = 0;
  }

  if (src == INT32_MIN) {
    dst->bits[0] = (unsigned int)INT32_MAX + 1;
  } else if (sign > 0) {
    dst->bits[0] = (unsigned int)(-src);
  } else {
    dst->bits[0] = (unsigned int)(src);
  }

  set_scale_dec(dst, 0);
  set_sign_dec(dst, sign);
  return SUCCESS;
}

int s21_from_decimal_to_int(s21_decimal src, int* dst) {
  int scale = check_scale_dec(&src);
  if ((dst == NULL) || (scale > 28)) return ERROR;

  int err_flag = 0;
  int sign = check_sign_dec(src);

  while (scale > 0) {
    s21_div_by_10(&src);
    scale--;
  }

  if (src.bits[1] != 0 || src.bits[2] != 0 ||
      src.bits[0] > INT32_MAX + (sign ? 1U : 0U)) {
    *dst = 0;
    err_flag = 1;
  } else {
    int temp = (int)src.bits[0];
    if (sign > 0) {
      if (temp == (int)(INT32_MAX + 1U)) {
        *dst = INT32_MIN;
      } else {
        *dst = -temp;
      }
    } else {
      *dst = temp;
    }
  }
  return err_flag;
}

int s21_from_float_to_decimal(float src, s21_decimal* dst) {
  if (dst == NULL) return ERROR;
  int err_flag = 0;
  if (fabs(src) < S21_MIN_DEC_MODULUS) {
    for (int i = 0; i < 4; i++) {
      dst->bits[i] = 0;
    }
    err_flag = 1;
  } else if (fabs(src) > S21_MAX_DEC_MODULUS) {
    err_flag = 1;
  } else {
    for (int i = 0; i < 4; i++) {
      dst->bits[i] = 0;
    }
    int sign = 0;
    if (src < 0) {
      sign = 1;
      src = -(src);
    }
    long int new = (long int)src;
    long int exp = 0;
    while (src - ((float)new / (long int)(pow(10, exp))) != 0) {
      exp++;
      new = src*(long int)(pow(10, exp));
    }
    s21_from_int_to_decimal(new, dst);
    if (sign) {
      set_sign_dec(dst, 1);
    }
    dst->bits[3] += exp << 16;
  }
  return err_flag;
}

int s21_from_decimal_to_float(s21_decimal src, float* dst) {
  int err_flag = 0;
  int scale_src = check_scale_dec(&src);

  if ((dst == NULL) || (scale_src > 28))
    err_flag = ERROR;
  else {
    *dst = 0;
    int minus = 1;
    long double res = 0, two = 1;
    int exp = get_exp_dec(src);
    if (check_sign_dec(src) == 1) minus = -1;
    for (int k = 0; k < 96; k++) {
      if (check_bits_dec(src, k)) {
        res += two;
      }
      two *= 2;
    }
    for (int k = 0; k < exp; k++) {
      res /= 10;
    }
    *dst = minus * res;
  }
  return err_flag;
}
