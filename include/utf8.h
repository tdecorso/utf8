#ifndef H_UTF8
#define H_UTF8

#include <stdint.h>
#include <stddef.h>

typedef uint32_t utf8_char;

/*
    Encode an utf8 codepoint in a char buffer. Returns 0 on success and 1 otherwise.
    The 'at' pointer gets incremented according to the number of octects of the codepoint.
*/
int utf8_encode(utf8_char c, char *out, size_t* at, size_t len);

/*
    Decode a char buffer of length 'len' at position 'at' into a utf8 codepoint.
    Returns 0 on success and 1 otherwise.
    The 'at' pointer gets incremented according to the number of octects of the codepoint.
*/
int utf8_decode(const char* buffer, size_t len, size_t* at, utf8_char *out);

/*
    Decode a char buffer of length 'len' at position 'at' into a utf8 codepoint.
    Returns 0 on success and 1 otherwise.
    Use this version if you don't want to update the index 'at' while decoding.
*/
int utf8_decode_const(const char* buffer, size_t len, size_t at, utf8_char *out);

#endif // H_UTF8
