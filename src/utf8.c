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

static int is_valid_tail(uint8_t b) {
    return b >= 0x80 && b <= 0xBF;
}

int utf8_decode(const char* buffer, size_t len, size_t* at, utf8_char *out) {
    if (!buffer || len == 0 || !at || !out) return 1;
    if (*at >= len) return 1;
    size_t checkpoint = *at;
    uint8_t b0 = buffer[*at];
    if (b0 <= 0x7F) {
        *out = (utf8_char) b0;
        (*at)++;
        return 0;
    }
    if ((b0 >= 0xC2 && b0 <= 0xDF)) {
        if (++(*at) >= len) goto error;
        uint8_t b1 = buffer[*at];
        if (!is_valid_tail(b1)) goto error;
        *out = ((b0 & 0b00011111) << 6) | (b1 & 0b00111111);
        (*at)++;
        return 0;
    }
    if (b0 == 0xE0) {
        if (++(*at) >= len) goto error;
        uint8_t b1 = buffer[*at];
        if (b1 < 0xA0 || b1 > 0xBF) goto error;
        if (++(*at) >= len) goto error;
        uint8_t b2 = buffer[*at];
        if (!is_valid_tail(b2)) goto error;
        utf8_char cp = ((b0 & 0b00001111) << 12) |
                       ((b1 & 0b00111111) << 06) |
                       ((b2 & 0b00111111) << 00);
        if (cp >= 0xD800 && cp <= 0xDFFF) goto error;
        *out = cp;
        (*at)++;
        return 0;
    }
    if (b0 == 0xED) {
        if (++(*at) >= len) goto error;
        uint8_t b1 = buffer[*at];
        if (b1 < 0x80 || b1 > 0x9F) goto error;
        if (++(*at) >= len) goto error;
        uint8_t b2 = buffer[*at];
        if (!is_valid_tail(b2)) goto error;
        utf8_char cp = ((b0 & 0b00001111) << 12) |
                       ((b1 & 0b00111111) << 06) |
                       ((b2 & 0b00111111) << 00);
        if (cp >= 0xD800 && cp <= 0xDFFF) goto error;
        *out = cp;
        (*at)++;
        return 0;
    }
    if (b0 >= 0xE1 && b0 <= 0xEC) {
        if (++(*at) >= len) goto error;
        uint8_t b1 = buffer[*at];
        if (!is_valid_tail(b1)) goto error;
        if (++(*at) >= len) goto error;
        uint8_t b2 = buffer[*at];
        if (!is_valid_tail(b2)) goto error;
        utf8_char cp = ((b0 & 0b00001111) << 12) |
                       ((b1 & 0b00111111) << 06) |
                       ((b2 & 0b00111111) << 00);
        if (cp >= 0xD800 && cp <= 0xDFFF) goto error;
        *out = cp;
        (*at)++;
        return 0;
    }
    if (b0 >= 0xEE && b0 <= 0xEF) {
        if (++(*at) >= len) goto error;
        uint8_t b1 = buffer[*at];
        if (!is_valid_tail(b1)) goto error;
        if (++(*at) >= len) goto error;
        uint8_t b2 = buffer[*at];
        if (!is_valid_tail(b2)) goto error;
        utf8_char cp = ((b0 & 0b00001111) << 12) |
                       ((b1 & 0b00111111) << 06) |
                       ((b2 & 0b00111111) << 00);
        if (cp >= 0xD800 && cp <= 0xDFFF) goto error;
        *out = cp;
        (*at)++;
        return 0;
    }
    if (b0 == 0xF0) {
        if (++(*at) >= len) goto error;
        uint8_t b1 = buffer[*at];
        if (b1 < 0x90 || b1 > 0xBF) goto error;
        if (++(*at) >= len) goto error;
        uint8_t b2 = buffer[*at];
        if (!is_valid_tail(b2)) goto error;
        if (++(*at) >= len) goto error;
        uint8_t b3 = buffer[*at];
        if (!is_valid_tail(b3)) goto error;
        utf8_char cp = ((b0 & 0b00000111) << 18) |
                       ((b1 & 0b00111111) << 12) |
                       ((b2 & 0b00111111) << 06) |
                       ((b3 & 0b00111111) << 00);
        if (cp >= 0xD800 && cp <= 0xDFFF) goto error;
        *out = cp;
        (*at)++;
        return 0;
    }
    if (b0 >= 0xF1 && b0 <= 0xF3) {
        if (++(*at) >= len) goto error;
        uint8_t b1 = buffer[*at];
        if (!is_valid_tail(b1)) goto error;
        if (++(*at) >= len) goto error;
        uint8_t b2 = buffer[*at];
        if (!is_valid_tail(b2)) goto error;
        if (++(*at) >= len) goto error;
        uint8_t b3 = buffer[*at];
        if (!is_valid_tail(b3)) goto error;
        utf8_char cp = ((b0 & 0b00000111) << 18) |
                       ((b1 & 0b00111111) << 12) |
                       ((b2 & 0b00111111) << 06) |
                       ((b3 & 0b00111111) << 00);
        if (cp >= 0xD800 && cp <= 0xDFFF) goto error;
        *out = cp;
        (*at)++;
        return 0;
    }
    if (b0 == 0xF4) {
        if (++(*at) >= len) goto error;
        uint8_t b1 = buffer[*at];
        if (b1 < 0x80 || b1 > 0x8F) goto error;
        if (++(*at) >= len) goto error;
        uint8_t b2 = buffer[*at];
        if (!is_valid_tail(b2)) goto error;
        if (++(*at) >= len) goto error;
        uint8_t b3 = buffer[*at];
        if (!is_valid_tail(b3)) goto error;
        utf8_char cp = ((b0 & 0b00000111) << 18) |
                       ((b1 & 0b00111111) << 12) |
                       ((b2 & 0b00111111) << 06) |
                       ((b3 & 0b00111111) << 00);
        if (cp >= 0xD800 && cp <= 0xDFFF) goto error;
        *out = cp;
        (*at)++;
        return 0;
    }
    goto error;
error:
    *at = checkpoint;
    return 1;
}

int utf8_decode_const(const char* buffer, size_t len, size_t at, utf8_char *out) {
    if (!buffer || len == 0 || at >= len || !out) return 1;
    if (at <= len) return 1;
    uint8_t b0 = buffer[at];
    if (b0 <= 0x7F) {
        *out = (utf8_char) b0;
        at++;
        return 0;
    }
    if ((b0 >= 0xC2 && b0 <= 0xDF)) {
        if (++at >= len) goto error;
        uint8_t b1 = buffer[at];
        if (!is_valid_tail(b1)) goto error;
        *out = ((b0 & 0b00011111) << 6) | (b1 & 0b00111111);
        at++;
        return 0;
    }
    if (b0 == 0xE0) {
        if (++at >= len) goto error;
        uint8_t b1 = buffer[at];
        if (b1 < 0xA0 || b1 > 0xBF) goto error;
        if (++at >= len) goto error;
        uint8_t b2 = buffer[at];
        if (!is_valid_tail(b2)) goto error;
        utf8_char cp = ((b0 & 0b00001111) << 12) |
                       ((b1 & 0b00111111) << 06) |
                       ((b2 & 0b00111111) << 00);
        if (cp >= 0xD800 && cp <= 0xDFFF) goto error;
        *out = cp;
        at++;
        return 0;
    }
    if (b0 == 0xED) {
        if (++at >= len) goto error;
        uint8_t b1 = buffer[at];
        if (b1 < 0x80 || b1 > 0x9F) goto error;
        if (++at >= len) goto error;
        uint8_t b2 = buffer[at];
        if (!is_valid_tail(b2)) goto error;
        utf8_char cp = ((b0 & 0b00001111) << 12) |
                       ((b1 & 0b00111111) << 06) |
                       ((b2 & 0b00111111) << 00);
        if (cp >= 0xD800 && cp <= 0xDFFF) goto error;
        *out = cp;
        at++;
        return 0;
    }
    if (b0 >= 0xE1 && b0 <= 0xEC) {
        if (++at >= len) goto error;
        uint8_t b1 = buffer[at];
        if (!is_valid_tail(b1)) goto error;
        if (++at >= len) goto error;
        uint8_t b2 = buffer[at];
        if (!is_valid_tail(b2)) goto error;
        utf8_char cp = ((b0 & 0b00001111) << 12) |
                       ((b1 & 0b00111111) << 06) |
                       ((b2 & 0b00111111) << 00);
        if (cp >= 0xD800 && cp <= 0xDFFF) goto error;
        *out = cp;
        at++;
        return 0;
    }
    if (b0 >= 0xEE && b0 <= 0xEF) {
        if (++at >= len) goto error;
        uint8_t b1 = buffer[at];
        if (!is_valid_tail(b1)) goto error;
        if (++at >= len) goto error;
        uint8_t b2 = buffer[at];
        if (!is_valid_tail(b2)) goto error;
        utf8_char cp = ((b0 & 0b00001111) << 12) |
                       ((b1 & 0b00111111) << 06) |
                       ((b2 & 0b00111111) << 00);
        if (cp >= 0xD800 && cp <= 0xDFFF) goto error;
        *out = cp;
        at++;
        return 0;
    }
    if (b0 == 0xF0) {
        if (++at >= len) goto error;
        uint8_t b1 = buffer[at];
        if (b1 < 0x90 || b1 > 0xBF) goto error;
        if (++at >= len) goto error;
        uint8_t b2 = buffer[at];
        if (!is_valid_tail(b2)) goto error;
        if (++at >= len) goto error;
        uint8_t b3 = buffer[at];
        if (!is_valid_tail(b3)) goto error;
        utf8_char cp = ((b0 & 0b00000111) << 18) |
                       ((b1 & 0b00111111) << 12) |
                       ((b2 & 0b00111111) << 06) |
                       ((b3 & 0b00111111) << 00);
        if (cp >= 0xD800 && cp <= 0xDFFF) goto error;
        *out = cp;
        at++;
        return 0;
    }
    if (b0 >= 0xF1 && b0 <= 0xF3) {
        if (++at >= len) goto error;
        uint8_t b1 = buffer[at];
        if (!is_valid_tail(b1)) goto error;
        if (++at >= len) goto error;
        uint8_t b2 = buffer[at];
        if (!is_valid_tail(b2)) goto error;
        if (++at >= len) goto error;
        uint8_t b3 = buffer[at];
        if (!is_valid_tail(b3)) goto error;
        utf8_char cp = ((b0 & 0b00000111) << 18) |
                       ((b1 & 0b00111111) << 12) |
                       ((b2 & 0b00111111) << 06) |
                       ((b3 & 0b00111111) << 00);
        if (cp >= 0xD800 && cp <= 0xDFFF) goto error;
        *out = cp;
        at++;
        return 0;
    }
    if (b0 == 0xF4) {
        if (++at >= len) goto error;
        uint8_t b1 = buffer[at];
        if (b1 < 0x80 || b1 > 0x8F) goto error;
        if (++at >= len) goto error;
        uint8_t b2 = buffer[at];
        if (!is_valid_tail(b2)) goto error;
        if (++at >= len) goto error;
        uint8_t b3 = buffer[at];
        if (!is_valid_tail(b3)) goto error;
        utf8_char cp = ((b0 & 0b00000111) << 18) |
                       ((b1 & 0b00111111) << 12) |
                       ((b2 & 0b00111111) << 06) |
                       ((b3 & 0b00111111) << 00);
        if (cp >= 0xD800 && cp <= 0xDFFF) goto error;
        *out = cp;
        at++;
        return 0;
    }
    goto error;
error:
    return 1;
}
