#include "vectoolkit.h"

#include <string.h>

void vectoolkit_swap_impl(void *elems, size_t elem_size, size_t i, size_t j)
{
    unsigned char tmp[elem_size];
    unsigned char *base = elems;

    memcpy(tmp, base + i * elem_size, elem_size);
    memcpy(base + i * elem_size, base + j * elem_size, elem_size);
    memcpy(base + j * elem_size, tmp, elem_size);
}

bool vectoolkit_insert_at_impl(void *elems, size_t *count, size_t cap,
                               size_t elem_size, size_t index)
{
    unsigned char *base = elems;

    if (!elems || !count || index > *count || *count >= cap)
        return false;

    if (index < *count) {
        memmove(base + (index + 1) * elem_size,
                base + index * elem_size,
                (*count - index) * elem_size);
    }
    (*count)++;
    return true;
}

bool vectoolkit_remove_at_impl(void *elems, size_t *count, size_t elem_size,
                               size_t index)
{
    unsigned char *base = elems;

    if (!elems || !count || index >= *count)
        return false;

    if (index + 1 < *count) {
        memmove(base + index * elem_size,
                base + (index + 1) * elem_size,
                (*count - index - 1) * elem_size);
    }
    (*count)--;
    return true;
}

bool vectoolkit_remove_swap_impl(void *elems, size_t *count, size_t elem_size,
                                 size_t index)
{
    unsigned char *base = elems;

    if (!elems || !count || index >= *count)
        return false;

    if (index + 1 < *count) {
        memcpy(base + index * elem_size,
               base + (*count - 1) * elem_size,
               elem_size);
    }
    (*count)--;
    return true;
}
