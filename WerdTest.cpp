/**
 * Unit Tests for the class
**/

#include <gtest/gtest.h>
#include "Werd.h"

class WerdTest : public ::testing::Test
{
	protected:
		WerdTest(){} //constructor runs before each test
		virtual ~WerdTest(){} //destructor cleans up after tests
		virtual void SetUp(){} //sets up before each test (after constructor)
		virtual void TearDown(){} //clean up after each test, (before destructor)
};


TEST(WerdTest, guesses_new_game_starts_at_zero) {
  Werd game("Secret");
  ASSERT_EQ(0u, game.guesses());
};

TEST(WerdTest, guess_exact_match_returns_true) {
  Werd game("Secret");
  ASSERT_TRUE(game.guess("Secret"));
}

TEST(WerdTest, guess_same_length_mismatch_returns_false) {
  Werd game("Secret");
  ASSERT_FALSE(game.guess("Sacred"));
}

TEST(WerdTest, guess_same_length_mismatch_increments_guesses) {
  Werd game("Secret");
  game.guess("Sacred");
  ASSERT_EQ(1u, game.guesses());
}

TEST(WerdTest, guess_shorter_word_doesnt_increment_guesses) {
  Werd game("Secret");
  game.guess("Sec");
  ASSERT_EQ(0u, game.guesses());
}

TEST(WerdTest, guess_after_limit_reached_doesnt_increment_guesses) {
  Werd game("a");
  for (int i = 0; i < 100; i++) game.guess("b");
  unsigned int at_limit = game.guesses();
  game.guess("b");
  ASSERT_EQ(at_limit, game.guesses());
}

TEST(WerdTest, distance_identical_word_is_zero) {
  Werd game("Secret");
  ASSERT_EQ(0u, game.distance("Secret"));
}

TEST(WerdTest, distance_some_letters_different_counts_each) {
  Werd game("Secret");
  ASSERT_EQ(2u, game.distance("Sacred"));
}

TEST(WerdTest, distance_different_case_counts_as_different) {
  Werd game("Secret");
  ASSERT_EQ(5u, game.distance("SECRET"));
}

TEST(WerdTest, distance_shorter_word_is_secret_length) {
  Werd game("Secret");
  ASSERT_EQ(6u, game.distance("Sec"));
}
