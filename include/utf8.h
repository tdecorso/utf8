#ifndef H_UTF8
#define H_UTF8

#include <stdint.h>
#include <stddef.h>

typedef uint32_t utf8_char;

int utf8_encode(utf8_char c, char *out, size_t* at, size_t len);

#endif // H_UTF8
