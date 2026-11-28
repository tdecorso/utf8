#include "utf8.h"

static size_t utf8_len(utf8_char c) {
    if (c <= 0x0007F)                  return 1;
    if (c >= 0x00080 && c <= 0x0007FF) return 2;
    if (c >= 0x00800 && c <= 0x00FFFF) return 3;
    if (c >= 0x10000 && c <= 0x10FFFF) return 4;
    return SIZE_MAX;
}

#include <stdio.h>

int utf8_encode(utf8_char c, char *out, size_t* at, size_t len) {
    size_t cp_len = utf8_len(c);
    if (cp_len == SIZE_MAX) return 1;
    if (!out || !at || len < cp_len || cp_len > len - *at) return 1;
    switch (cp_len) {
    case 1: {
        out[*at] = (char) c;
        (*at)++;
        return 0;
    }
    case 2: {
        out[(*at)++] = 0b11000000 | ((c >> 6) & 0b00011111);
        out[(*at)++] = 0b10000000 | ((c >> 0) & 0b00111111);
        return 0;
    }
    case 3: {
        out[(*at)++] = 0b11100000 | ((c >> 12) & 0b00001111);
        out[(*at)++] = 0b10000000 | ((c >> 06) & 0b00111111);
        out[(*at)++] = 0b10000000 | ((c >> 00) & 0b00111111);
        return 0;
    }
    case 4: {
        out[(*at)++] = 0b11110000 | ((c >> 18) & 0b00000111);
        out[(*at)++] = 0b10000000 | ((c >> 12) & 0b00111111);
        out[(*at)++] = 0b10000000 | ((c >> 06) & 0b00111111);
        out[(*at)++] = 0b10000000 | ((c >> 00) & 0b00111111);
        return 0;
    }
    default: break;
    }
    return 1;
}
