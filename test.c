#include "arena.h"
#include "test/munit/munit.h"
#include <stdint.h>
#include <limits.h>

static MunitResult 
test_arena_alloc_release(const MunitParameter params[], void* data){
  Arena *arena = ArenaAlloc(10);
  // allocation should work for simple case
  munit_assert_not_null(arena);
  // buffer must be allocated
  munit_assert_not_null(arena->buffer);
  munit_assert_uint64(10, ==, arena->capacity);
  // position must be zero at the start
  munit_assert_uint64(0, == , arena->position);

  ArenaRelease(arena);

  // we want a NULL when the arena allocation fails
  Arena *too_large_arena = ArenaAlloc(UINT64_MAX);
  munit_assert_null(too_large_arena);

  return MUNIT_OK;
}

// example struct to test the allocation
typedef struct {
  char * string;
  int integer;
  float float32;
  double float64;
} example_t ;


static MunitResult 
test_simple_push(const MunitParameter params[], void* data){
  Arena *arena = ArenaAlloc(40);

  void *alloc = ArenaPush(arena, 8, 1);
  munit_assert_not_null(alloc);
  munit_assert_uint64(8, ==, arena->position);

  void *new_alloc = ArenaPush(arena, 20, 1);
  munit_assert_not_null(new_alloc);
  munit_assert_uint64(28, ==, arena->position);

  ArenaRelease(arena);
  return MUNIT_OK;
}

static MunitResult 
test_arena_zero_init(const MunitParameter params[], void* data){
  Arena *arena = ArenaAlloc(1000);
  // push an array and check that it is actually zeros
  uint64_t length = munit_rand_int_range(2,  50);
  float *array = PushArray(arena, float, length);
  for (int i=0; i < length; i++) {
    munit_assert_float(array[i], ==, 0);
  }

  // push a non trivial object and check that zeroing works
  example_t *example = PushStruct(arena, example_t);

  munit_assert_ptr_null(example->string);
  munit_assert_int(example->integer, == , 0);
  munit_assert_float(example->float32, ==, 0);
  munit_assert_double(example->float64, == , 0);

  ArenaRelease(arena);
  return MUNIT_OK;
}

static MunitResult
test_pop_to_position(const MunitParameter params[], void* data){
  // create a non trivial position to pop to
  Arena *arena = ArenaAlloc(50);
  PushStruct(arena, double);
  PushStruct(arena, uint64_t);
  uint64_t position = arena->position;
  // push another object
  PushStruct(arena, int);
  // and free it 
  ArenaPopTo(arena, position);
  munit_assert_uint64(position, ==, arena->position);

  // no change when pos > arena position
    uint64_t pos = munit_rand_int_range(position, 300);
  ArenaPopTo(arena, pos);
  munit_assert_uint64(position, ==, arena->position);

  ArenaRelease(arena);
  return MUNIT_OK;
}

static MunitResult
test_pop_size(const MunitParameter params[], void* data){
  uint64_t capacity = munit_rand_int_range(50, 200);
  Arena *arena = ArenaAlloc(capacity);

  uint64_t push = munit_rand_int_range(10, capacity);
  PushArray(arena, char, push);

  uint64_t pop = munit_rand_int_range(1, push);
  ArenaPop(arena, pop);
  munit_assert_uint64(arena->position, ==, push - pop);

  ArenaPop(arena, UINT64_MAX);
  munit_assert_uint64(arena->position, ==, 0);

  ArenaRelease(arena);
  return MUNIT_OK;
}

static MunitResult
test_clear_arena(const MunitParameter params[], void* data){
  Arena *arena = ArenaAlloc(100);
  int *  array = PushArray(arena, int, 20);
  munit_assert_not_null(array);
  ArenaClear(arena);
  // newly added data should have the same address as the first buffer element
  int *val = PushStruct(arena, int);
  munit_assert_not_null(val);
  munit_assert_ptr_equal(val, arena->buffer);
  ArenaRelease(arena);
  return MUNIT_OK;
}

static MunitResult test_alignment(const MunitParameter params[], void* data){
  Arena *arena = ArenaAlloc(200);

  // Create a misaligned position
  char *c = PushStruct(arena, char);
  munit_assert_not_null(c);
  munit_assert_uint64(arena->position, ==, 1);

  // uint64_t needs 8 byte alignment
  uint64_t *val = PushStruct(arena, uint64_t);
  munit_assert_not_null(val);

  // Assert the pointer address is aligned
  // The address should be divisible by 8
  // Note that the casting to a unitptr_t allows us to treat it
  // as a regular integer
  munit_assert_uint64((uintptr_t)val % 8, ==, 0);

  // Assert the position includes the padding 
  //(1 byte data + 7 bytes padding + 8 bytes data)
  munit_assert_uint64(arena->position, ==, 16);

  // manual alignment for power of 2
  const uint64_t aligns[] = {2, 4, 8, 16, 32, 64};
  uint64_t alignment = aligns[munit_rand_int_range(0, 3)];
  void *ptr = ArenaPush(arena, 20, alignment);
  munit_assert_not_null(ptr);
  munit_assert_uint64((uintptr_t)ptr % alignment, ==, 0);

  ArenaRelease(arena);
  return MUNIT_OK;
}

static MunitTest tests[] = {
    { "/alloc_release", test_arena_alloc_release, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL },
    { "/simple_push", test_simple_push, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL },
    { "/zero_init", test_arena_zero_init, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL },
    { "/pop_to_position", test_pop_to_position, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL },
    { "/pop_size", test_pop_size, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL },
    { "/clear_arena", test_clear_arena, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL },
    { "/alignment", test_alignment, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL },
    { NULL, NULL, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL } // required by the API
};

static const MunitSuite test_suite = {
    (char*)"/arena_tests",
    tests, 
    NULL,
    100,
    MUNIT_SUITE_OPTION_NONE
};


int main(int argc, char *argv[]) {
    return munit_suite_main(&test_suite, NULL, argc, argv);
}

