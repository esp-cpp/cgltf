#define CGLTF_IMPLEMENTATION
#include "../cgltf.h"

#include <cstring>

static void check(const char* a, const char* b, cgltf_size size) {
    if (strcmp(a, b) != 0 || strlen(a) != size) {
        fprintf(stderr, "Mismatch detected.\n");
        exit(1);
    }
}

int main(int, char**)
{
    char string[64];
    cgltf_size size;

    // cgltf_decode_string
    strcpy(string, "");
    size = cgltf_decode_string(string);
    check(string, "", size);

    strcpy(string, "nothing to replace");
    size = cgltf_decode_string(string);
    check(string, "nothing to replace", size);

    strcpy(string, "\\\" \\/ \\\\ \\b \\f \\r \\n \\t \\u0030");
    size = cgltf_decode_string(string);
    check(string, "\" / \\ \b \f \r \n \t 0", size);

    strcpy(string, "test \\u121b\\u130d\\u1294\\u1276\\u127d test");
    size = cgltf_decode_string(string);
    check(string, "test ማግኔቶች test", size);

    // surrogate pairs are one character of four bytes
    strcpy(string, "\\ud83d\\ude80 \\uD800\\uDC00\\udbff\\udfff");
    size = cgltf_decode_string(string);
    check(string, "\xF0\x9F\x9A\x80 \xF0\x90\x80\x80\xF4\x8F\xBF\xBF", size);

    // half of one is no character
    strcpy(string, "\\ud83d \\ud83d\\u0030\\ude80\\ud83d\\ud83d\\ude80\\ud83d");
    size = cgltf_decode_string(string);
    check(string, "\xEF\xBF\xBD \xEF\xBF\xBD\x30\xEF\xBF\xBD\xEF\xBF\xBD\xF0\x9F\x9A\x80\xEF\xBF\xBD", size);

    // cgltf_decode_uri
    strcpy(string, "");
    size = cgltf_decode_uri(string);
    check(string, "", size);

    strcpy(string, "nothing to replace");
    size = cgltf_decode_uri(string);
    check(string, "nothing to replace", size);

    strcpy(string, "%2F%D0%BA%D0%B8%D1%80%D0%B8%D0%BB%D0%BB%D0%B8%D1%86%D0%B0");
    size = cgltf_decode_uri(string);
    check(string, "/кириллица", size);

    strcpy(string, "test%20%E1%88%9B%E1%8C%8D%E1%8A%94%E1%89%B6%E1%89%BD%20test"); 
    size = cgltf_decode_uri(string);
    check(string, "test ማግኔቶች test", size);

    strcpy(string, "%%2F%X%AX%%2F%%");
    size = cgltf_decode_uri(string);
    check(string, "%/%X%AX%/%%", size);

    return 0;
}
