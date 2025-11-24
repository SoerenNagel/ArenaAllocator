#include "arena.h"
#include <stdio.h>
#include <string.h>

Arena *ArenaAlloc(uint64_t capacity){
  Arena *arena = malloc(sizeof(Arena));
  if (arena == NULL){
    fprintf(stderr, "ERROR: Arena allocation failed.");
    return NULL;
  }
  arena->buffer = (char *)malloc(capacity);
  arena->position = 0;
  arena->capacity = capacity;
  if (arena->buffer == NULL) {
    free(arena);
    return NULL;}
  return arena;
  }


void ArenaRelease(Arena *arena){
  if (arena == NULL) {
    fprintf(stderr, "`NULL` passed to `ArenaRelease`");
    return;
  }
  free(arena->buffer);
  free(arena);
}

uint64_t ArenaPos(Arena *arena){
  return arena->position;
}

void *ArenaPushNoZero(Arena *arena, uint64_t size, uint64_t alignment){
  if (arena == NULL) {
    fprintf(stderr, "`NULL` passed to `ArenaPushNoZero`");
    return NULL;
  }

  uint64_t aligned_position = ARENA_ALIGN_UP(arena->position, alignment);

  uint64_t new_position = aligned_position + size;
  if (new_position > arena->capacity){
    fprintf(stderr, "ERROR: `ArenaPushNoZero` attempted to push elements that exceec capacity.");
    exit(1);
  }

  arena->position = new_position;
  return (void*)(arena->buffer + aligned_position);
}

void *ArenaPush(Arena *arena, uint64_t size, uint64_t alignment){
  if (arena == NULL) {
    fprintf(stderr, "`NULL` passed `ArenaPush`");
    return NULL;
  }

  void *result = ArenaPushNoZero(arena, size, alignment);
  if (result == NULL) {
    return NULL;
  }

  // zero the allocation
  memset(result, 0, size);
  return result;
  }

void ArenaPop(Arena *arena, uint64_t size){
  if (arena == NULL) {
    fprintf(stderr, "`NULL` passed to `ArenaPop`");
    return;
  }
  if (size > arena->position) {
    fprintf(stderr, "WARNING: ArenaPop tried to pop %lu bytes, but only %lu bytes are available.\n", 
                (unsigned long)size, (unsigned long)arena->position);
    ArenaClear(arena);
    return;
  }
  arena->position -= size;
}

void ArenaPopTo(Arena *arena, uint64_t pos){
  if (arena == NULL) {
    fprintf(stderr, "ERROR: `NULL` passed to `ArenaPopTo`.");
    return;
  }
  if (pos <= arena->position) {
    arena->position = pos;
  }else {
    fprintf(stderr, "ERROR: `pos` needs to be smller then Arena position.");
  }
}

void ArenaClear(Arena *arena){
  if (arena == NULL) {
    fprintf(stderr, "`NULL` passed `ArenaClear`");
    return;
  }
  arena->position = 0;
}
