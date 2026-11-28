#include "utf8.h"
#include <string.h>
#include <stdio.h>

#define ASSERT(cond) do {                                        \
    if (!(cond)) {                                               \
        fprintf(stderr, "Assertion failed at %d\n", __LINE__);   \
        return 1;                                                \
    }                                                            \
} while (0)

#define TEST(f) do {            \
    if ((f)()) return 1;        \
} while (0)

int test_decode_ascii_octect_valid() {
    char *string = "H";
    utf8_char decoded;
    size_t at = 0;
    ASSERT(utf8_decode(string, 1, &at, &decoded) == 0);
    ASSERT(decoded == 'H');
    ASSERT(at == 1);
    return 0;
}

int test_decode_ascii_octect_not_valid() {
    char *string = "Hello";
    utf8_char decoded[4];
    size_t at = 0;
    for (size_t i = 0; i < 4; i++) {
        ASSERT(utf8_decode(string, 4, &at, decoded) == 0);
    }
    ASSERT(utf8_decode(string, 4, &at, decoded) == 1);
    ASSERT(at == 4);
    return 0;
}

int test_decode_two_octects_valid() {
    char *string = "é";
    utf8_char decoded;
    size_t at = 0;
    ASSERT(utf8_decode(string, 2, &at, &decoded) == 0);
    ASSERT(decoded == 0xE9);
    ASSERT(at == 2);
    return 0;
}

int test_decode_three_octects_valid() {
    char *string = "€";
    utf8_char decoded;
    size_t at = 0;
    ASSERT(utf8_decode(string, 3, &at, &decoded) == 0);
    ASSERT(decoded == 0x20AC);
    ASSERT(at == 3);
    return 0;
}

int test_decode_four_octects_valid() {
    char *string = "😀";
    utf8_char decoded;
    size_t at = 0;
    ASSERT(utf8_decode(string, 4, &at, &decoded) == 0);
    ASSERT(decoded == 0x1F600);
    ASSERT(at == 4);
    return 0;
}

int main(void) {
    TEST(test_decode_ascii_octect_valid);
    TEST(test_decode_ascii_octect_not_valid);
    TEST(test_decode_two_octects_valid);
    TEST(test_decode_three_octects_valid);
    TEST(test_decode_four_octects_valid);
    return 0;
}
