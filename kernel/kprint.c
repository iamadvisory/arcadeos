/* 
 * arcadeos/kernel/kprint.c
 *
 * Copyright (C) 2026 iamadvisory
 */

#include <stddef.h>
#include <flanterm.h>
#include "kprint.h"

static struct flanterm_context *ctx = NULL;

void kprint_set_ctx(struct flanterm_context *c)
{
   ctx = c; 
}

void kprint(const char *str)
{
    if (ctx != NULL && str != NULL) {
        size_t len = 0;
        while (str[len] != '\0') {
            len++;
        }

        flanterm_write(ctx, str, len);
    } else {
        return;
    }
}
