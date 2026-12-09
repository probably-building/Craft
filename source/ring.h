#ifndef _ring_h_
#define _ring_h_

#include <stddef.h>

typedef enum {
    BLOCK,
    LIGHT,
    KEY,
    COMMIT,
    EXIT
} RingEntryType;

typedef struct {
    RingEntryType type;
    int p;
    int q;
    int x;
    int y;
    int z;
    int w;
    int key;
} RingEntry;

typedef struct {
    size_t capacity;
    size_t start;
    size_t end;
    RingEntry *data;
} Ring;

void ring_alloc(Ring *ring, size_t capacity);
void ring_free(Ring *ring);
int ring_empty(Ring *ring);
int ring_full(Ring *ring);
size_t ring_size(Ring *ring);
void ring_grow(Ring *ring);
void ring_put(Ring *ring, RingEntry *entry);
void ring_put_block(Ring *ring, int p, int q, int x, int y, int z, int w);
void ring_put_light(Ring *ring, int p, int q, int x, int y, int z, int w);
void ring_put_key(Ring *ring, int p, int q, int key);
void ring_put_commit(Ring *ring);
void ring_put_exit(Ring *ring);
int ring_get(Ring *ring, RingEntry *entry);

#endif
