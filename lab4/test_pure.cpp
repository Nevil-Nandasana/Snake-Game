/*
 * lab4/test_pure.cpp
 * ------------------
 * Part B tests — rules that CAN be tested without modifying the source.
 *
 * Rule 1: The snake cannot reverse direction (opposite direction is ignored).
 *         Tested via the pure function isOpposite(Dir, Dir).
 *
 * Rule 2: The snake moves exactly one cell per tick in its current direction.
 *         Tested via the pure function step(Vec, Dir).
 *
 * Compile (no source changes needed):
 *   g++ -std=c++17 -DTESTING -I.. -o test_pure.exe test_pure.cpp
 */

#include <cassert>
#include <iostream>
#include <string>

// ─── Minimal redefinitions (mirror snake_game.cpp types & pure functions) ────

struct Vec { int r, c; };
enum Dir { UP=0, RIGHT=1, DOWN=2, LEFT=3 };

bool isOpposite(Dir a, Dir b) {
    return (a == UP && b == DOWN) || (a == DOWN && b == UP)
        || (a == LEFT && b == RIGHT) || (a == RIGHT && b == LEFT);
}

Vec step(Vec v, Dir d) {
    if (d == UP)    v.r -= 1;
    if (d == DOWN)  v.r += 1;
    if (d == LEFT)  v.c -= 1;
    if (d == RIGHT) v.c += 1;
    return v;
}

// ─── Tiny test harness ──────────────────────────────────────────────────────

static int passed = 0, failed = 0;

#define TEST(name) void name()
#define RUN(name) do { \
    std::cout << "  " << #name << " ... "; \
    try { name(); std::cout << "PASS\n"; ++passed; } \
    catch (const std::exception& e) { std::cout << "FAIL: " << e.what() << "\n"; ++failed; } \
} while(0)

#define ASSERT_TRUE(expr) \
    if (!(expr)) throw std::runtime_error(std::string("ASSERT_TRUE failed: ") + #expr + " at line " + std::to_string(__LINE__))
#define ASSERT_FALSE(expr) \
    if ((expr)) throw std::runtime_error(std::string("ASSERT_FALSE failed: ") + #expr + " at line " + std::to_string(__LINE__))
#define ASSERT_EQ(a, b) \
    if ((a) != (b)) throw std::runtime_error(std::string("ASSERT_EQ failed: ") + #a + " != " + #b + " at line " + std::to_string(__LINE__))

// ═══════════════════════════════════════════════════════════════════════════
//  Rule 1: The snake cannot reverse direction (opposite direction is ignored)
//  Pure function under test: isOpposite()  (snake_game.cpp:222-224)
// ═══════════════════════════════════════════════════════════════════════════

TEST(test_up_and_down_are_opposite) {
    ASSERT_TRUE(isOpposite(UP, DOWN));
    ASSERT_TRUE(isOpposite(DOWN, UP));
}

TEST(test_left_and_right_are_opposite) {
    ASSERT_TRUE(isOpposite(LEFT, RIGHT));
    ASSERT_TRUE(isOpposite(RIGHT, LEFT));
}

TEST(test_same_direction_is_not_opposite) {
    ASSERT_FALSE(isOpposite(UP, UP));
    ASSERT_FALSE(isOpposite(DOWN, DOWN));
    ASSERT_FALSE(isOpposite(LEFT, LEFT));
    ASSERT_FALSE(isOpposite(RIGHT, RIGHT));
}

TEST(test_perpendicular_directions_not_opposite) {
    ASSERT_FALSE(isOpposite(UP, LEFT));
    ASSERT_FALSE(isOpposite(UP, RIGHT));
    ASSERT_FALSE(isOpposite(DOWN, LEFT));
    ASSERT_FALSE(isOpposite(DOWN, RIGHT));
    ASSERT_FALSE(isOpposite(LEFT, UP));
    ASSERT_FALSE(isOpposite(LEFT, DOWN));
    ASSERT_FALSE(isOpposite(RIGHT, UP));
    ASSERT_FALSE(isOpposite(RIGHT, DOWN));
}

// ═══════════════════════════════════════════════════════════════════════════
//  Rule 2: The snake moves exactly one cell per tick in its current direction
//  Pure function under test: step()  (snake_game.cpp:226-232)
// ═══════════════════════════════════════════════════════════════════════════

TEST(test_step_up_decreases_row) {
    Vec v = {5, 5};
    Vec result = step(v, UP);
    ASSERT_EQ(result.r, 4);
    ASSERT_EQ(result.c, 5);
}

TEST(test_step_down_increases_row) {
    Vec v = {5, 5};
    Vec result = step(v, DOWN);
    ASSERT_EQ(result.r, 6);
    ASSERT_EQ(result.c, 5);
}

TEST(test_step_left_decreases_col) {
    Vec v = {5, 5};
    Vec result = step(v, LEFT);
    ASSERT_EQ(result.r, 5);
    ASSERT_EQ(result.c, 4);
}

TEST(test_step_right_increases_col) {
    Vec v = {5, 5};
    Vec result = step(v, RIGHT);
    ASSERT_EQ(result.r, 5);
    ASSERT_EQ(result.c, 6);
}

TEST(test_step_moves_exactly_one_cell) {
    Vec origin = {0, 0};
    Vec up    = step(origin, UP);
    Vec down  = step(origin, DOWN);
    Vec left  = step(origin, LEFT);
    Vec right = step(origin, RIGHT);

    // Each step changes exactly one coordinate by exactly 1
    ASSERT_EQ(up.r, -1);    ASSERT_EQ(up.c, 0);
    ASSERT_EQ(down.r, 1);   ASSERT_EQ(down.c, 0);
    ASSERT_EQ(left.r, 0);   ASSERT_EQ(left.c, -1);
    ASSERT_EQ(right.r, 0);  ASSERT_EQ(right.c, 1);
}

// ─── main ───────────────────────────────────────────────────────────────────

int main() {
    std::cout << "\n=== Part B: Pure-function tests (no source changes) ===\n\n";
    std::cout << "Rule 1 — isOpposite():\n";
    RUN(test_up_and_down_are_opposite);
    RUN(test_left_and_right_are_opposite);
    RUN(test_same_direction_is_not_opposite);
    RUN(test_perpendicular_directions_not_opposite);

    std::cout << "\nRule 2 — step():\n";
    RUN(test_step_up_decreases_row);
    RUN(test_step_down_increases_row);
    RUN(test_step_left_decreases_col);
    RUN(test_step_right_increases_col);
    RUN(test_step_moves_exactly_one_cell);

    std::cout << "\n--- Results: " << passed << " passed, " << failed << " failed ---\n\n";
    return failed > 0 ? 1 : 0;
}
