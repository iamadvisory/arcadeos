/* 
 * arcadeos/mm/mem.c
 *
 * Copyright (C) 2026 iamadvisory
 */

#ifndef ARCADEOS_MM_MEM_H
#define ARCADEOS_MM_MEM_H

#include <stddef.h>
#include <stdint.h>

void *memset(void *s, int c, size_t n);
void *memcpy(void *dest, const void *src, size_t n);
void *memmove(void *dest, const void *src, size_t n);
int memcmp(const void *s1, const void *s2, size_t n);

#endif
