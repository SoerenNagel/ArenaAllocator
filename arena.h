#ifndef ARENA_H
#define ARENA_H

#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>

#define ARENA_ALIGN_UP(ptr, align) (((ptr) + (align) - 1) & ~((align) - 1))

#define PushStruct(arena, type) \
    (type*)ArenaPush((arena), sizeof(type), _Alignof(type))

#define PushArray(arena, type, count) \
    (type*)ArenaPush((arena), sizeof(type) * (count), _Alignof(type))

#define ARENA_ALIGN_UP(ptr, align) (((ptr) + (align) - 1) & ~((align) - 1))

typedef struct {
  char *buffer;
  uint64_t position;
  uint64_t capacity;
} Arena;

Arena *ArenaAlloc(uint64_t capacity);
void ArenaRelease(Arena *arena);

uint64_t ArenaPos(Arena *arena);

void *ArenaPushNoZero(Arena *arena, uint64_t size, uint64_t alignment);
void *ArenaPush(Arena *arena, uint64_t size, uint64_t alignment);

void ArenaPop(Arena *arena, uint64_t size);
void ArenaPopTo(Arena *arena, uint64_t pos);

void ArenaClear(Arena *arena);

#endif
