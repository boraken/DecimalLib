# s21_decimal

A static C library implementing the `decimal` type — a 128-bit fixed-point number designed for financial calculations where the rounding errors of `float`/`double` (IEEE 754) are unacceptable.

Supported range: `-79,228,162,514,264,337,593,543,950,335` to `+79,228,162,514,264,337,593,543,950,335`, with up to 28 decimal places. The default value is `0`.

## Binary representation

A decimal is stored as a 1-bit sign, a 96-bit unsigned integer, and a scaling factor (a power of 10 from 0 to 28) that defines the position of the decimal point:

```c
typedef struct {
  unsigned int bits[4];
} s21_decimal;
```

- `bits[0]`, `bits[1]`, `bits[2]` — low, middle, and high 32 bits of the 96-bit integer;
- `bits[3]` — sign and scale:
  - bits 0–15 — unused, must be zero;
  - bits 16–23 — exponent (0–28), the power of 10 to divide the integer by;
  - bits 24–30 — unused, must be zero;
  - bit 31 — sign (`0` — positive, `1` — negative).

Negative and positive zero are distinct bit patterns but compare as equal. Trailing zeros may be preserved and do not affect arithmetic or comparison results.

## API

### Arithmetic

| Operator | Function |
| --- | --- |
| `+` | `int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result)` |
| `-` | `int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result)` |
| `*` | `int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result)` |
| `/` | `int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result)` |

Return codes: `0` — OK, `1` — overflow (too large / +∞), `2` — underflow (too small / −∞), `3` — division by zero.

Results that do not fit into the mantissa are banker's-rounded, e.g. `79,228,162,514,264,337,593,543,950,335 − 0.6 = 79,228,162,514,264,337,593,543,950,334`.

### Comparison

| Operator | Function |
| --- | --- |
| `<` | `int s21_is_less(s21_decimal, s21_decimal)` |
| `<=` | `int s21_is_less_or_equal(s21_decimal, s21_decimal)` |
| `>` | `int s21_is_greater(s21_decimal, s21_decimal)` |
| `>=` | `int s21_is_greater_or_equal(s21_decimal, s21_decimal)` |
| `==` | `int s21_is_equal(s21_decimal, s21_decimal)` |
| `!=` | `int s21_is_not_equal(s21_decimal, s21_decimal)` |

Return value: `1` — TRUE, `0` — FALSE.

### Conversion

| Conversion | Function |
| --- | --- |
| `int` → `decimal` | `int s21_from_int_to_decimal(int src, s21_decimal *dst)` |
| `float` → `decimal` | `int s21_from_float_to_decimal(float src, s21_decimal *dst)` |
| `decimal` → `int` | `int s21_from_decimal_to_int(s21_decimal src, int *dst)` |
| `decimal` → `float` | `int s21_from_decimal_to_float(s21_decimal src, float *dst)` |

Return codes: `0` — OK, `1` — conversion error.

Notes:
- `float` values with `0 < |x| < 1e-28` return an error and set the result to `0`; values with `|x|` above the decimal range or equal to infinity return an error.
- `float` input is rounded to at most 7 significant decimal digits.
- `decimal` → `int` truncates the fractional part (`0.9` → `0`).

### Other

| Function | Description |
| --- | --- |
| `int s21_floor(s21_decimal value, s21_decimal *result)` | Rounds toward negative infinity. |
| `int s21_round(s21_decimal value, s21_decimal *result)` | Rounds to the nearest integer. |
| `int s21_truncate(s21_decimal value, s21_decimal *result)` | Discards the fractional part, including trailing zeros. |
| `int s21_negate(s21_decimal value, s21_decimal *result)` | Multiplies the value by −1. |

Return codes: `0` — OK, `1` — calculation error.

## Build

Requirements: `gcc` (C11), `make`, [Check](https://libcheck.github.io/check/) for unit tests, `gcovr` for the coverage report.

```sh
cd src
make            # build the static library s21_decimal.a
make test       # build and run unit tests
make gcov_report# generate an HTML coverage report in src/gcov_report/
make clean      # remove build artifacts
```

## Implementation notes

- C11, POSIX.1-2017; no `__int128`, no legacy or deprecated APIs.
- Structured programming; every public function is prefixed with `s21_`.
- Code style: [Google C++ Style Guide](https://google.github.io/styleguide/cppguide.html).
- Unit tests (Check) cover at least 80% of each function, verified with gcov.
