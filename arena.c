#include "arena.h"
#include <string.h>

Arena *ArenaAlloc(uint64_t capacity){
  Arena *arena = malloc(sizeof(Arena));
  arena->buffer = (char *)malloc(capacity);
  arena->position = 0;
  arena->capacity = capacity;
  if (arena->buffer == NULL) {
    free(arena);
    return NULL;}
  return arena;
  }


void ArenaRelease(Arena *arena){
  if (arena == NULL) {exit(1);}
  free(arena->buffer);
  free(arena);
}

uint64_t ArenaPos(Arena *arena){
  return arena->position;
}


void *ArenaPushNoZero(Arena *arena, uint64_t size, uint64_t alignment){
  if (arena == NULL) {exit(1);}

  uint64_t aligned_position = ARENA_ALIGN_UP(arena->position, alignment);

  uint64_t new_position = aligned_position + size;
  if (new_position > arena->capacity){
    return NULL;
  }

  arena->position = new_position;
  return (void*)(arena->buffer + aligned_position);
}

void *ArenaPush(Arena *arena, uint64_t size, uint64_t alignment){
  if (arena == NULL) {return NULL;}

  void *result = ArenaPushNoZero(arena, size, alignment);
  if (result == NULL) {exit(1);}

  // zero the allocatoing
  memset(result, 0, size);
  return result;
  }

void ArenaPop(Arena *arena, uint64_t size){
  if (arena == NULL) {exit(1);}
  if (size > arena->position) {exit(1);}
  arena->position -= size;
}

void ArenaPopTo(Arena *arena, uint64_t pos){
  if (arena == NULL) {exit(1);}
  if (pos <= arena->position) {
    arena->position = pos;
  }
}

void ArenaClear(Arena *arena){
  if (arena == NULL) {exit(1);}
  arena->position = 0;
}
