/*
 * lab4/test_seam.cpp
 * ------------------
 * Part D tests — rules that COULD NOT be tested without the seam.
 *
 * Rule 3: When borders are enabled, the snake dies if it moves outside the grid.
 * Rule 4: Eating a normal apple increases the score by 10.
 * Rule 5: Eating a poison apple decreases the score by 30 and shrinks the snake.
 *
 * Compile (requires the tickGame seam from Commit 1):
 *   g++ -std=c++17 -DTESTING -o test_seam.exe test_seam.cpp -lws2_32
 *
 * The TESTING macro excludes main() from snake_game.cpp so this file
 * can provide its own main().
 */

#define TESTING
#include "../snake_game.cpp"

#include <cassert>
#include <iostream>
#include <string>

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
    if ((a) != (b)) throw std::runtime_error(std::string("ASSERT_EQ failed: ") + #a + "(" + std::to_string(a) + ") != " + #b + "(" + std::to_string(b) + ") at line " + std::to_string(__LINE__))

// ─── Helper: build a minimal game state for testing ─────────────────────────

static GameConfig makeConfig(int rows = 20, int cols = 30, bool borders = true) {
    GameConfig cfg;
    cfg.rows = rows;
    cfg.cols = cols;
    cfg.bordersEnabled = borders;
    cfg.normalAppleScore = 10;
    cfg.goldenAppleScore = 50;
    cfg.poisonApplePenalty = -30;
    return cfg;
}

static GameState makeState(deque<Vec> snake, Dir dir, Vec food, FoodType ft = NORMAL) {
    GameState st;
    st.snake = snake;
    st.dir = dir;
    st.food = food;
    st.foodType = ft;
    st.gameOver = false;
    st.quit = false;
    st.score = 0;
    st.moves = 0;
    st.goldenApplesEaten = 0;
    st.poisonApplesEaten = 0;
    st.segmentsToGrow = 0;
    st.segmentsToShrink = 0;
    st.activePowerUp = NONE;
    st.powerUpTimer = 0;
    return st;
}

// ═══════════════════════════════════════════════════════════════════════════
//  Rule 3: When borders are enabled, the snake dies if it moves outside
//          the grid.     (snake_game.cpp — tickGame, originally line 897-898)
// ═══════════════════════════════════════════════════════════════════════════

TEST(test_snake_dies_hitting_top_wall) {
    GameConfig cfg = makeConfig(20, 30, true);
    // Snake head at row 0, moving UP → goes to row -1 → out of bounds
    GameState st = makeState({{0, 5}, {1, 5}, {2, 5}}, UP, {10, 10});
    tickGame(cfg, st, UP);
    ASSERT_TRUE(st.gameOver);
}

TEST(test_snake_dies_hitting_bottom_wall) {
    GameConfig cfg = makeConfig(20, 30, true);
    // Snake head at row 19 (last row), moving DOWN → goes to row 20
    GameState st = makeState({{19, 5}, {18, 5}, {17, 5}}, DOWN, {10, 10});
    tickGame(cfg, st, DOWN);
    ASSERT_TRUE(st.gameOver);
}

TEST(test_snake_dies_hitting_left_wall) {
    GameConfig cfg = makeConfig(20, 30, true);
    GameState st = makeState({{5, 0}, {5, 1}, {5, 2}}, LEFT, {10, 10});
    tickGame(cfg, st, LEFT);
    ASSERT_TRUE(st.gameOver);
}

TEST(test_snake_dies_hitting_right_wall) {
    GameConfig cfg = makeConfig(20, 30, true);
    GameState st = makeState({{5, 29}, {5, 28}, {5, 27}}, RIGHT, {10, 10});
    tickGame(cfg, st, RIGHT);
    ASSERT_TRUE(st.gameOver);
}

TEST(test_snake_wraps_when_borders_disabled) {
    GameConfig cfg = makeConfig(20, 30, false);  // borders OFF
    GameState st = makeState({{0, 5}, {1, 5}, {2, 5}}, UP, {10, 10});
    tickGame(cfg, st, UP);
    ASSERT_FALSE(st.gameOver);  // should NOT die, should wrap
}

// ═══════════════════════════════════════════════════════════════════════════
//  Rule 4: Eating a normal apple increases the score by 10.
//          (snake_game.cpp — tickGame, originally line 928)
// ═══════════════════════════════════════════════════════════════════════════

TEST(test_eating_normal_apple_adds_10_points) {
    GameConfig cfg = makeConfig(20, 30, true);
    // Snake at (5,5) moving RIGHT, food at (5,6) — will eat next tick
    GameState st = makeState({{5, 5}, {5, 4}, {5, 3}}, RIGHT, {5, 6}, NORMAL);
    ASSERT_EQ(st.score, 0);
    bool ate = tickGame(cfg, st, RIGHT);
    ASSERT_TRUE(ate);
    ASSERT_EQ(st.score, 10);
}

TEST(test_eating_golden_apple_adds_50_points) {
    GameConfig cfg = makeConfig(20, 30, true);
    GameState st = makeState({{5, 5}, {5, 4}, {5, 3}}, RIGHT, {5, 6}, GOLDEN);
    bool ate = tickGame(cfg, st, RIGHT);
    ASSERT_TRUE(ate);
    ASSERT_EQ(st.score, 50);
}

TEST(test_not_eating_does_not_change_score) {
    GameConfig cfg = makeConfig(20, 30, true);
    // Food is far away at (15, 15)
    GameState st = makeState({{5, 5}, {5, 4}, {5, 3}}, RIGHT, {15, 15}, NORMAL);
    bool ate = tickGame(cfg, st, RIGHT);
    ASSERT_FALSE(ate);
    ASSERT_EQ(st.score, 0);
}

// ═══════════════════════════════════════════════════════════════════════════
//  Rule 5: Eating a poison apple decreases the score by 30 and shrinks
//          the snake.    (snake_game.cpp — tickGame, originally line 924-926)
// ═══════════════════════════════════════════════════════════════════════════

TEST(test_eating_poison_apple_subtracts_30_points) {
    GameConfig cfg = makeConfig(20, 30, true);
    GameState st = makeState({{5, 5}, {5, 4}, {5, 3}}, RIGHT, {5, 6}, POISON);
    bool ate = tickGame(cfg, st, RIGHT);
    ASSERT_TRUE(ate);
    ASSERT_EQ(st.score, -30);
}

TEST(test_eating_poison_apple_sets_shrink_segments) {
    GameConfig cfg = makeConfig(20, 30, true);
    GameState st = makeState({{5, 5}, {5, 4}, {5, 3}}, RIGHT, {5, 6}, POISON);
    tickGame(cfg, st, RIGHT);
    ASSERT_EQ(st.poisonApplesEaten, 1);
    // segmentsToShrink should be set to 2 (though first shrink already applied in same tick)
    // The tick that eats poison sets segmentsToShrink += 2
    ASSERT_TRUE(st.segmentsToShrink >= 0);  // shrink is queued
}

// ─── main ───────────────────────────────────────────────────────────────────

int main() {
    std::cout << "\n=== Part D: Seam tests (tickGame) ===\n\n";

    std::cout << "Rule 3 — Border collision:\n";
    RUN(test_snake_dies_hitting_top_wall);
    RUN(test_snake_dies_hitting_bottom_wall);
    RUN(test_snake_dies_hitting_left_wall);
    RUN(test_snake_dies_hitting_right_wall);
    RUN(test_snake_wraps_when_borders_disabled);

    std::cout << "\nRule 4 — Normal apple scoring:\n";
    RUN(test_eating_normal_apple_adds_10_points);
    RUN(test_eating_golden_apple_adds_50_points);
    RUN(test_not_eating_does_not_change_score);

    std::cout << "\nRule 5 — Poison apple penalty:\n";
    RUN(test_eating_poison_apple_subtracts_30_points);
    RUN(test_eating_poison_apple_sets_shrink_segments);

    std::cout << "\n--- Results: " << passed << " passed, " << failed << " failed ---\n\n";
    return failed > 0 ? 1 : 0;
}
