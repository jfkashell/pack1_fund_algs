#include "func.h"

status_code_t string_to_long(const char *str, long long *result) {
    if (str == NULL || *str == '\0') return STATUS_ERROR_EMPTY_INPUT;

    const char *p = str;
    int sign = 1;

    if (*p == '-') {
        sign = -1;
        p++;
    } else if (*p == '+') {
        p++;
    }

    if (!isdigit(*p)) return STATUS_ERROR_INVALID_INPUT;

    long long acc = 0;
    while (*p != '\0') {
        if (!isdigit(*p)) return STATUS_ERROR_INVALID_INPUT;
        
        int digit = *p - '0';

        if (sign == 1) {
            if (acc > (LLONG_MAX - digit) / 10) return STATUS_ERROR_OVERFLOW;
        } else {
            if ((-acc) < (LLONG_MIN + digit) / 10) return STATUS_ERROR_OVERFLOW;
        }

        acc = acc * 10 + digit;
        p++;
    }

    *result = acc * sign;
    return STATUS_OK;
}

status_code_t task_h(long long x, int *buffer, size_t *count) {
    if (x == 0) return STATUS_ERROR_INVALID_INPUT;
    
    long long abs_x = (x < 0) ? -x : x;
    if (abs_x > 100) return STATUS_ERROR_NO_RESULT;

    size_t found = 0;
    for (int i = 1; i <= 100; ++i) {
        if (i % abs_x == 0) {
            buffer[found++] = i;
        }
    }

    *count = found;
    return (found > 0) ? STATUS_OK : STATUS_ERROR_NO_RESULT;
}

status_code_t task_p(long long x, bool *is_prime) {
    if (x <= 1) return STATUS_ERROR_INVALID_INPUT;

    if (x <= 3) {
        *is_prime = true;
        return STATUS_OK;
    }
    if (x % 2 == 0 || x % 3 == 0) {
        *is_prime = false;
        return STATUS_OK;
    }

    for (long long i = 5; i * i <= x; i += 6) {
        if (x % i == 0 || x % (i + 2) == 0) {
            *is_prime = false;
            return STATUS_OK;
        }
    }

    *is_prime = true;
    return STATUS_OK;
}

status_code_t task_s(long long x, char *buffer, size_t size) {
    if (buffer == NULL || size == 0) return STATUS_ERROR_MEMORY;

    long long temp = (x < 0) ? -x : x;
    char temp_buf[65]; 
    int idx = 0;

    if (temp == 0) {
        temp_buf[idx++] = '0';
    } else {
        while (temp > 0) {
            int rem = temp % 16;
            if (rem < 10) temp_buf[idx++] = rem + '0';
            else temp_buf[idx++] = rem - 10 + 'A';
            temp /= 16;
        }
    }

    size_t needed_len = 0;
    if (x < 0) needed_len++;
    needed_len += idx;
    if (idx > 1) needed_len += (idx - 1);
    needed_len++;

    if (size < needed_len) return STATUS_ERROR_MEMORY;

    char *out_ptr = buffer;
    if (x < 0) {
        *out_ptr++ = '-';
        *out_ptr++ = ' ';
    }

    for (int i = idx - 1; i >= 0; i--) {
        *out_ptr++ = temp_buf[i];
        if (i > 0) *out_ptr++ = ' ';
    }
    *out_ptr = '\0';

    return STATUS_OK;
}

status_code_t task_e(long long x, long long result_table[10][10]) {
    if (x <= 0 || x > 10) return STATUS_ERROR_INVALID_INPUT;

    for (int base = 1; base <= 10; ++base) {
        long long current = 1;
        for (int exp = 1; exp <= x; ++exp) {
            current *= base; 
            result_table[base-1][exp-1] = current;
        }
    }
    return STATUS_OK;
}

status_code_t task_a(long long x, long long *sum) {
    if (x < 1) return STATUS_ERROR_INVALID_INPUT;

    if (x > 3037000499LL) return STATUS_ERROR_OVERFLOW;

    *sum = (x * (x + 1)) / 2;
    return STATUS_OK;
}

status_code_t task_f(long long x, unsigned long long *fact) {
    if (x < 0) return STATUS_ERROR_INVALID_INPUT;
    if (x > 20) return STATUS_ERROR_OVERFLOW;

    unsigned long long res = 1;
    for (long long i = 2; i <= x; ++i) {
        res *= (unsigned long long)i;
    }
    
    *fact = res;
    return STATUS_OK;
}