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

int test_encode_ascii_octect_valid() {
     utf8_char to_encode = 'H';
     char encoded[4];
     size_t at = 0;
     ASSERT(utf8_encode(to_encode, encoded, &at, 4) == 0);
     ASSERT(encoded[0] == 'H');
     ASSERT(at == 1);
     return 0;
}

int test_encode_ascii_octect_not_valid() {
     utf8_char to_encode[] = {'H', 'e', 'l', 'l', 'o'};
     char encoded[4];
     size_t at = 0;
     for (size_t i = 0; i < 4; i++) {
         ASSERT(utf8_encode(to_encode[i], encoded, &at, 4) == 0);
     }
     ASSERT(utf8_encode(to_encode[4], encoded, &at, 4) == 1);
     ASSERT(at == 4);
     return 0;
}

int test_encode_two_octects_valid() {
     utf8_char to_encode = 0xE9; // é
     char encoded[2];
     size_t at = 0;
     ASSERT(utf8_encode(to_encode, encoded, &at, 2) == 0);
     ASSERT(strcmp(encoded, "é") == 0);
     ASSERT(at == 2);
     return 0;
}

int test_encode_three_octects_valid() {
     utf8_char to_encode = 0x20AC; // €
     char encoded[3];
     size_t at = 0;
     ASSERT(utf8_encode(to_encode, encoded, &at, 3) == 0);
     ASSERT(strcmp(encoded, "€") == 0);
     ASSERT(at == 3);
     return 0;
}

int test_encode_four_octects_valid() {
     utf8_char to_encode = 0x1F600; // 😀
     char encoded[4];
     size_t at = 0;
     ASSERT(utf8_encode(to_encode, encoded, &at, 43) == 0);
     ASSERT(strcmp(encoded, "😀") == 0);
     ASSERT(at == 4);
     return 0;
}

int main(void) {
    TEST(test_encode_ascii_octect_valid);
    TEST(test_encode_ascii_octect_not_valid);
    TEST(test_encode_two_octects_valid);
    TEST(test_encode_three_octects_valid);
    TEST(test_encode_four_octects_valid);
    return 0;
}
