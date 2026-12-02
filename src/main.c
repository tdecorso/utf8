#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utf8.h"

int main(void) {
    const char *buffer = "Aé€🌍";
    const size_t len = strlen(buffer);

    utf8_string s;
    if (utf8_string_init(&s, buffer, len)) {
        printf("Error: could not initialize UTF-8 string.\n");
        return 1;
    }

    char *serialized;
    if (utf8_string_serialize(&s, &serialized)) {
        printf("Error: could not serialize UTF-8 string.\n");
        utf8_string_free(&s);
        return 1;
    }

    printf("Serialized: %s\n", serialized);
    free(serialized);
    utf8_string_free(&s);

    return 0;
}
