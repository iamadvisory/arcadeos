/* 
 * arcadeos/kernel/kprint.h
 *
 * Copyright (C) 2026 iamadvisory
 */

#ifndef ARCADEOS_KPRINT_HH
#define ARCADEOS_KPRINT_HH

#include <flanterm.h>

void kprint_set_ctx(struct flanterm_context *c);
void kprint(const char *str);

#endif
