/* Single-threaded PocketJS host: no allocation from interrupts. */
#include <stdint.h>
#include <stddef.h>
#include "st7305.h"
#ifdef POCKET_HOST_TEST
#include <stdlib.h>
#include <stdio.h>
#endif
#define HEAP_BYTES (48u * 1024u)
static union { uint64_t align; uint8_t bytes[HEAP_BYTES]; } heap __attribute__((aligned(16)));
typedef struct { uint32_t size, used, reserved[2]; } Block;
volatile uint32_t pocket_heap_used, pocket_heap_peak, pocket_error;
static int heap_ready;
void *pocket_alloc(size_t size, size_t align) {
    uint32_t off = 0;
    if (!size) size = 1;
    if (align > 16 || size > HEAP_BYTES - sizeof(Block)) return 0;
    size = (size + 15) & ~(size_t)15;
    if (!heap_ready) {
        ((Block *)heap.bytes)->size = HEAP_BYTES - sizeof(Block);
        heap_ready = 1;
    }
    while (off < HEAP_BYTES) {
        Block *b = (Block *)(heap.bytes + off);
        if (!b->used && b->size >= size) {
            if (b->size >= size + sizeof(Block) + 16) {
                Block *n = (Block *)((uint8_t *)(b + 1) + size);
                n->size = b->size - size - sizeof(Block); n->used = 0;
                b->size = size;
            }
            b->used = 1; pocket_heap_used += b->size + sizeof(Block);
            if (pocket_heap_used > pocket_heap_peak) pocket_heap_peak = pocket_heap_used;
            return b + 1;
        }
        off += sizeof(Block) + b->size;
    }
    return 0;
}
void pocket_free(void *p) {
    if (!p) return;
    Block *b = (Block *)p - 1;
    b->used = 0; pocket_heap_used -= b->size + sizeof(Block);
    for (uint32_t off = 0; off < HEAP_BYTES;) {
        Block *a = (Block *)(heap.bytes + off);
        uint32_t next = off + sizeof(Block) + a->size;
        if (!a->used && next < HEAP_BYTES && !((Block *)(heap.bytes + next))->used)
            a->size += sizeof(Block) + ((Block *)(heap.bytes + next))->size;
        else off = next;
    }
}
void pocket_fault(uint32_t code) {
    pocket_error = code;
#ifdef POCKET_HOST_TEST
    fprintf(stderr, "Pocket fault %u, heap used=%u peak=%u\n", code, pocket_heap_used, pocket_heap_peak);
    exit(1);
#endif
    /* Visible fault marker; debugger can inspect pocket_error/heap_peak. */
    ST7305_Clear(); ST7305_FillRect(0, 0, 400, 8, 1); ST7305_Flush();
    for (;;) {}
}
