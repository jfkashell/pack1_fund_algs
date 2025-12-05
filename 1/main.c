#include "func.h"

void print_error(status_code_t status) {
    switch (status) {
        case STATUS_ERROR_INVALID_INPUT:
            printf("Error: Invalid input or constraints violated.\n");
            break;
        case STATUS_ERROR_OVERFLOW:
            printf("Error: Arithmetic overflow.\n");
            break;
        case STATUS_ERROR_NO_RESULT:
            printf("No result found.\n");
            break;
        case STATUS_ERROR_MEMORY:
            printf("Error: Memory issue.\n");
            break;
        case STATUS_ERROR_EMPTY_INPUT:
            printf("Error: Empty input.\n");
            break;
        default:
            printf("Error: Unknown error.\n");
            break;
    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("To run: %s <number> <flag>\n", argv[0]);
        return STATUS_ERROR_INVALID_INPUT;
    }

    long long x;
    status_code_t st_conv = string_to_long(argv[1], &x);
    if (st_conv != STATUS_OK) {
        print_error(st_conv);
        return st_conv;
    }

    const char *flag_str = argv[2];
    if ((flag_str[0] != '-' && flag_str[0] != '/') || strlen(flag_str) != 2) {
        printf("Error: Invalid flag format\n");
        return STATUS_ERROR_INVALID_INPUT;
    }

    char flag = flag_str[1];
    status_code_t status = STATUS_OK;

    switch (flag) {
        case 'h': {
            int buffer[100];
            size_t count = 0;
            status = task_h(x, buffer, &count);
            if (status == STATUS_OK) {
                printf("Multiples of %lld within 100: ", x);
                for (size_t i = 0; i < count; ++i) {
                    printf("%d ", buffer[i]);
                }
                printf("\n");
            } else if (status == STATUS_ERROR_NO_RESULT) {
                printf("No multiples found\n");
                status = STATUS_OK;
            }
            break;
        }
        case 'p': {
            bool is_prime;
            status = task_p(x, &is_prime);
            if (status == STATUS_OK) {
                printf(is_prime ? "Prime\n" : "Composite\n");
            }
            break;
        }
        case 's': {
            char hex_buf[128];
            status = task_s(x, hex_buf, sizeof(hex_buf));
            if (status == STATUS_OK) {
                printf("Hex split: %s\n", hex_buf);
            }
            break;
        }
        case 'e': {
            long long table[10][10];
            status = task_e(x, table);
            if (status == STATUS_OK) {
                for (int base = 1; base <= 10; ++base) {
                    printf("Base %2d: ", base);
                    for (int exp = 1; exp <= x; ++exp) {
                        printf("%lld ", table[base-1][exp-1]);
                    }
                    printf("\n");
                }
            }
            break;
        }
        case 'a': {
            long long sum;
            status = task_a(x, &sum);
            if (status == STATUS_OK) {
                printf("Sum 1..%lld: %lld\n", x, sum);
            }
            break;
        }
        case 'f': {
            unsigned long long fact;
            status = task_f(x, &fact);
            if (status == STATUS_OK) {
                printf("Factorial: %llu\n", fact);
            }
            break;
        }
        default:
            printf("Error: Unknown flag '%c'\n", flag);
            return STATUS_ERROR_INVALID_INPUT;
    }

    if (status != STATUS_OK) {
        print_error(status);
    }

    return (status == STATUS_OK) ? 0 : 1;
}