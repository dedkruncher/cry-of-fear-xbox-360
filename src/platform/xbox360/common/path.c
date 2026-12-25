#include "cf_platform_path.h"

static int is_separator(char c)
{
    return c == '/' || c == '\\';
}

static int fail(char *output, size_t capacity)
{
    if (output != 0 && capacity > 0)
        output[0] = '\0';
    return -1;
}

int cf_path_normalize(const char *input, char *output, size_t capacity)
{
    size_t i = 0;
    size_t o = 0;

    if (input == 0 || output == 0 || capacity == 0)
        return fail(output, capacity);

    output[0] = '\0';

    /* Game data paths are always relative; reject rooted and drive paths. */
    if (input[0] == '\0' || is_separator(input[0]))
        return fail(output, capacity);

    while (input[i] != '\0') {
        size_t component_start;
        size_t component_length;

        while (is_separator(input[i]))
            ++i;

        if (input[i] == '\0')
            break;

        component_start = i;
        while (input[i] != '\0' && !is_separator(input[i])) {
            if (input[i] == ':')
                return fail(output, capacity);
            ++i;
        }
        component_length = i - component_start;

        if (component_length == 1 && input[component_start] == '.')
            continue;

        if (component_length == 2 &&
            input[component_start] == '.' &&
            input[component_start + 1] == '.') {
            return fail(output, capacity);
        }

        if (o != 0) {
            if (o + 1 >= capacity)
                return fail(output, capacity);
            output[o++] = '/';
        }

        if (component_length >= capacity - o)
            return fail(output, capacity);

        {
            size_t j;
            for (j = 0; j < component_length; ++j)
                output[o++] = input[component_start + j];
        }
    }

    if (o == 0)
        return fail(output, capacity);

    if (o >= capacity)
        return fail(output, capacity);

    output[o] = '\0';
    return 0;
}
