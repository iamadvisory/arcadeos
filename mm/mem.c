/* 
 * arcadeos/mm/mem.c
 *
 * Copyright (C) 2026 iamadvisory
 */

#include <stddef.h>
#include <stdint.h>
#include "mem.h"

void *memset(void *s, int c, size_t n)
{
    unsigned char *p = s;
    unsigned char val = (unsigned char)c;

    for (size_t i = 0; i < n; i++) {
        p[i] = val;
    }

    return s;
}

void *memcpy(void *dest, const void *src, size_t n)
{
    unsigned char *d = dest;
    const unsigned char *s = src;

    for (size_t i = 0; i < n; i++) {
        d[i] = s[i];
    }

    return dest;
}

void *memmove(void *dest, const void *src, size_t n)
{
    unsigned char *d = dest;
    const unsigned char *s = src;

    if (d > s && d < s + n) {
        size_t i = n;
        while (i > 0) {
            i--;
            d[i] = s[i];
        }
    } else {
        for (size_t i = 0; i < n; i++) {
            d[i] = s[i];
        }
    }

    return dest;
}

int memcmp(const void *s1, const void *s2, size_t n)
{
    const unsigned char *a = s1;
    const unsigned char *b = s2;

    for (size_t i = 0; i < n; i++) {
        if (a[i] != b[i]) { 
            return (int)a[i] - (int)b[i];
        }
    }

    return 0;
}
