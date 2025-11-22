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
  ArenaRelease(arena);
  return MUNIT_OK;
}

static MunitResult
test_pop_size(const MunitParameter params[], void* data){
  Arena *arena = ArenaAlloc(10);

  PushArray(arena, char, 10);
  ArenaPop(arena, 3);
  munit_assert_uint64(arena->position, ==, 7);
  ArenaRelease(arena);
  return MUNIT_OK;
}

static MunitResult
test_clear_arena(const MunitParameter params[], void* data){
  Arena *arena = ArenaAlloc(100);
  PushArray(arena, int, 20);
  ArenaClear(arena);
  // newly added data should have the same address as the first buffer element
  int *val = PushStruct(arena, int);
  munit_assert_ptr_equal(val, arena->buffer);
  ArenaRelease(arena);
  return MUNIT_OK;
}

static MunitResult test_alignment(const MunitParameter params[], void* data){
  Arena *arena = ArenaAlloc(100);

  // Create a misaligned position
  PushStruct(arena, char);
  munit_assert_uint64(arena->position, ==, 1);

  // uint64_t needs 8 byte alignment
  uint64_t *val = PushStruct(arena, uint64_t);

  // Assert the pointer address is aligned
  // The address should be divisible by 8
  // Note that the casting to a unitptr_t allows us to treat it
  // as a regular integer
  munit_assert_uint64((uintptr_t)val % 8, ==, 0);

  // Assert the position includes the padding 
  //(1 byte data + 7 bytes padding + 8 bytes data)
  munit_assert_uint64(arena->position, ==, 16);

  ArenaRelease(arena);
  return MUNIT_OK;
}

static MunitTest tests[] = {
    { "/alloc_release", test_arena_alloc_release, NULL, NULL, MUNIT_TEST_OPTION_NONE, NULL },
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
    1,
    MUNIT_SUITE_OPTION_NONE
};


int main(int argc, char *argv[]) {
    return munit_suite_main(&test_suite, NULL, argc, argv);
}

