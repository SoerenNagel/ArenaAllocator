# Arena Imlementation

The implemntation is inspired by the Ryan Fleury talk and blog post abour Arena allocators.

## Key Usage

| Function/Macro | Purpose |
| :--- | :--- |
| `PushStruct(arena, type)` | Allocates and zeros a single instance of `type`. |
| `PushArray(arena, type, count)` | Allocates and zeros an array of `count` elements. |
| `ArenaClear(arena)` | **Instantaneous Reset.** Sets `arena->position = 0`, reclaiming all memory. |
| `ArenaPopTo(arena, pos)` | Rolls back the allocation pointer to a previously saved index (`pos`). |
| `ArenaPushNoZero(...)` | Allocates memory without zero-initialization (fastest path). |

## ERRORS

This implementation has a **strict** implementation:

- **Capacity Exceeded:** The program will terminate immediately with `exit(1)` upon overflow.
- **Pop Underflow:** Attempting to pop more memory than available results in a logged warning and a full **`ArenaClear()`** (arena reset).

## Tests

To test the allocator and verify alignment/bounds safety, use **ASan**.

```bash
export ASAN_OPTIONS=allocator_may_return_null=1
clang -g -fsanitize=address -Wall -Werror test.c arena.c test/munit/munit.c -o test.out
./arena_tests
```

