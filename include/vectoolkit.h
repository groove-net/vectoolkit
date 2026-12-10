#ifndef VECTOOLKIT_H
#define VECTOOLKIT_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>

/* Fixed-capacity vector macros.
   The vector type must have `elems` and a `size_t count` member. */

#define VEC_CAP(v) (sizeof((v).elems) / sizeof((v).elems[0]))
#define VEC_CLEAR(v) ((v).count = 0)
#define VEC_SIZE(v) ((v).count)
#define VEC_EMPTY(v) ((v).count == 0)
#define VEC_FULL(v) ((v).count >= VEC_CAP(v))
#define VEC_TRUNCATE(v, n)                                                     \
    do {                                                                       \
        size_t vec_n_ = (n);                                                   \
        if (vec_n_ < (v).count)                                                \
            (v).count = vec_n_;                                                \
    } while (0)
#define VEC_AT(v, i) ((v).elems[(i)])
#define VEC_FRONT(v) ((v).elems[0])
#define VEC_BACK(v) ((v).elems[(v).count - 1])

/* Returns true on success, false if the vector is full. */
#define VEC_PUSH_BACK(v, x)                                                    \
    ((v).count < VEC_CAP(v) ? ((v).elems[(v).count++] = (x), true) : false)

/* Unchecked: the vector must not be empty. */
#define VEC_POP_BACK(v) ((v).elems[--(v).count])

void vectoolkit_swap_impl(void *elems, size_t elem_size, size_t i, size_t j);

/* Unchecked: both indices must be in range. */
#define VEC_SWAP(v, i, j)                                                      \
    do {                                                                       \
        size_t vec_i_ = (i);                                                   \
        size_t vec_j_ = (j);                                                   \
        if (vec_i_ != vec_j_)                                                  \
            vectoolkit_swap_impl(                                              \
                (v).elems, sizeof((v).elems[0]), vec_i_, vec_j_                \
            );                                                                 \
    } while (0)

bool vectoolkit_insert_at_impl(
    void *elems, size_t *count, size_t cap, size_t elem_size, size_t index
);

#define VEC_INSERT_AT(v, i, x)                                                 \
    (vectoolkit_insert_at_impl(                                                \
         (v).elems, &(v).count, VEC_CAP(v), sizeof((v).elems[0]), (i)          \
     )                                                                         \
         ? ((v).elems[(i)] = (x), true)                                        \
         : false)

bool vectoolkit_remove_at_impl(
    void *elems, size_t *count, size_t elem_size, size_t index
);

#define VEC_REMOVE_AT(v, i)                                                    \
    vectoolkit_remove_at_impl((v).elems, &(v).count, sizeof((v).elems[0]), (i))

bool vectoolkit_remove_swap_impl(
    void *elems, size_t *count, size_t elem_size, size_t index
);

#define VEC_REMOVE_SWAP(v, i)                                                  \
    vectoolkit_remove_swap_impl(                                               \
        (v).elems, &(v).count, sizeof((v).elems[0]), (i)                       \
    )

#define VEC_SORT(v, cmp)                                                       \
    qsort((v).elems, (v).count, sizeof((v).elems[0]), (cmp))

/* Abort policy for vector operations. */
static inline void
vec_check(bool ok, const char *what, const char *file, int line)
{
    if (ok)
        return;
    fprintf(
        stderr,
        "%s:%d: %s: vector full\n",
        file ? file : "<unknown>",
        line,
        what ? what : "<vector>"
    );
    abort();
}

#define VEC_CHECK(expr) vec_check((expr), #expr, __FILE__, __LINE__)

#endif
