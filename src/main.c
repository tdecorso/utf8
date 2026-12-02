#include <stdio.h>
#include "utf8.h"

int main(void) {
    const char buffer[] = {
        0x41,                   // A       (1 byte, ASCII)
        0xC3, 0xA9,             // é       (2 bytes)
        0xE2, 0x82, 0xAC,       // €       (3 bytes)
        0xF0, 0x9F, 0x8C, 0x8D, // 🌍      (4 bytes)
        0x00,                   // embedded NUL
        0x42                    // B
    };
    const size_t len = sizeof buffer;

    utf8_string s;
    if (utf8_string_init(&s, buffer, len)) {
        printf("Error: could not initialize UTF-8 string.\n");
        return 1;
    }

    utf8_string_free(&s);

    return 0;
}
