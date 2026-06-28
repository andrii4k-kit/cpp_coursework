//
// Created by Marcel Auer on 20.05.2025.
//

// tests/InterfaceTests.cpp

#include <catch2/catch_all.hpp>
#include <memory>
#include <sstream>
#include "Checker.h"
#include "EasyGame.h"
#include "Game.h"
#include "Interface.h"
#include "Wordle.h"

/**
  * @brief Mock class for Checker.
  *
  * This class overrides the `check` method to return a fixed result for testing purposes.
  */
 class CheckerMock : public Checker {
  public:
   CheckerMock() : Checker() {}
   /**
    * @brief Mock implementation of the `check` method.
    * @param guess The guessed string.
    * @param solution The solution string.
    * @return A fixed array of values for testing.
    */
   static std::array<int, 5> check(const std::string&, const std::string&) {
     return {2, 1, 0, 1, 2};
   }
 };

 /**
  * @brief Mock class for Wordle.
  *
  * This class overrides the `getRandomWord` method to return a fixed word for testing purposes.
  */
 class WordleMock : public Wordle {
  public:
   WordleMock() : Wordle({}) {}
   /**
    * @brief Returns a fixed word.
    * @return The string "dummy".
    */
   std::string getRandomWord() { return "dummy"; }
 };

 /**
  * @brief Mock class for Game.
  *
  * This class overrides methods to return predefined values for testing purposes.
  */
 class GameMock : public Game {
  public:
   bool wonValue = false;  ///< Indicates whether the game is won.
   GameMock()
       : Game(6, std::make_unique<CheckerMock>(),
              std::make_unique<WordleMock>()) {}
   /**
    * @brief Mock implementation of the `won` method.
    * @return The value of `wonValue`.
    */
   bool won() override { return wonValue; }
   /**
    * @brief Mock implementation of the `enterWord` method.
    * @param word The entered word.
    * @return A fixed array of values for testing.
    */
   std::array<int, 5> enterWord(std::string) override { return {2, 1, 0, 1, 2}; }
 };

 /**
  * @brief Testable subclass of Interface.
  *
  * This class provides access to protected methods and attributes of Interface for testing purposes.
  */
 class TestableInterface : public Interface {
  public:
   using Interface::DisplaySymbols;
   using Interface::formatResult;
   using Interface::getSymbolForValue;
   using Interface::m_guesses;
   using Interface::m_results;
   using Interface::m_symbols;
   using Interface::printLegend;
   using Interface::printNextGuessPrompt;
   using Interface::printPreviousGuesses;
   using Interface::printState;

   /**
    * @brief Constructor for TestableInterface.
    * @param game A unique pointer to a Game object.
    */
   explicit TestableInterface(std::unique_ptr<Game> game)
       : Interface(std::move(game)) {}
   /**
    * @brief Returns the GameMock object.
    * @return A pointer to the GameMock object.
    */
   GameMock* getGame() { return static_cast<GameMock*>(game.get()); }
   /**
    * @brief Empty implementation of the `start` method.
    *
    * This method overrides the pure virtual method from the base class to allow instantiation of TestableInterface.
    */
   void start() override {}
 };

 /**
  * @brief Helper class to capture std::cout output.
  *
  * This class redirects std::cout output to an internal string stream.
  */
 class StdoutCapture {
   std::streambuf* oldCout;  ///< The original stream buffer of std::cout.
   std::ostringstream ss;    ///< The string stream to store the output.
  public:
   /**
    * @brief Constructor that sets up the redirection.
    */
   StdoutCapture() { oldCout = std::cout.rdbuf(ss.rdbuf()); }
   /**
    * @brief Destructor that restores the original redirection.
    */
   ~StdoutCapture() { std::cout.rdbuf(oldCout); }
   /**
    * @brief Returns the captured output.
    * @return A string containing the captured output.
    */
   std::string get() const { return ss.str(); }
 };

/**
 * @brief Tests the `getSymbolForValue` method of the Interface class.
 *
 * Checks if the correct symbols are returned for different values.
 */
TEST_CASE("Interface_getSymbolForValue") {
    auto interface = TestableInterface(std::make_unique<GameMock>());
    REQUIRE(interface.getSymbolForValue(2) == '='); ///< Symbol for correct letter in correct position.
    REQUIRE(interface.getSymbolForValue(1) == '-'); ///< Symbol for correct letter in wrong position.
    REQUIRE(interface.getSymbolForValue(0) == '.'); ///< Symbol for incorrect letter.
    REQUIRE(interface.getSymbolForValue(-1) == '.'); ///< Default symbol for invalid values.
    REQUIRE(interface.getSymbolForValue(99) == '.'); ///< Default symbol for invalid values.
}

/**
 * @brief Tests the `formatResult` method of the Interface class.
 *
 * Checks if an array of values is correctly formatted into a string of symbols.
 */
TEST_CASE("Interface_formatResult") {
    auto interface = TestableInterface(std::make_unique<GameMock>());
    REQUIRE(interface.formatResult({2,2,2,2,2}) == "====="); ///< All letters correct.
    REQUIRE(interface.formatResult({1,1,1,1,1}) == "-----"); ///< All letters in wrong position.
    REQUIRE(interface.formatResult({0,0,0,0,0}) == "....."); ///< All letters incorrect.
    REQUIRE(interface.formatResult({2,1,0,1,2}) == "=-.-="); ///< Mixed correct and incorrect letters.
}

/**
 * @brief Tests the `printLegend` method of the Interface class.
 *
 * Checks if the legend with symbol descriptions is printed correctly.
 */
TEST_CASE("Interface_printLegend") {
    auto interface = TestableInterface(std::make_unique<GameMock>());
    StdoutCapture cap;
    interface.printLegend();
    auto out = cap.get();
    REQUIRE(out.find("=: Correct letter in correct position") != std::string::npos);
    REQUIRE(out.find("-: Correct letter in wrong position") != std::string::npos);
    REQUIRE(out.find(".: Incorrect letter") != std::string::npos);
}

/**
 * @brief Tests the `printPreviousGuesses` method of the Interface class.
 *
 * Checks if previous guesses are printed correctly.
 */
TEST_CASE("Interface_printPreviousGuesses") {
    auto interface = TestableInterface(std::make_unique<GameMock>());
    SECTION("NoPreviousGuesses") {
        StdoutCapture cap;
        interface.printPreviousGuesses();
        auto out = cap.get();
        REQUIRE(out.find("Previous guesses:") != std::string::npos); ///< No previous guesses present.
        REQUIRE(out.find(" <- ") == std::string::npos);
    }
    SECTION("WithPreviousGuesses") {
        interface.m_guesses = {"hello", "world"}; ///< Example previous guesses.
        interface.m_results = {{2,1,0,0,1}, {0,2,1,0,2}}; ///< Results of previous guesses.
        StdoutCapture cap;
        interface.printPreviousGuesses();
        auto out = cap.get();
        REQUIRE(out.find(" <- hello") != std::string::npos);
        REQUIRE(out.find(" -> =-..-") != std::string::npos);
        REQUIRE(out.find(" <- world") != std::string::npos);
        REQUIRE(out.find(" -> .=-.=") != std::string::npos);
    }
}

/**
 * @brief Tests the `printNextGuessPrompt` method of the Interface class.
 *
 * Checks if the prompt for the next guess is printed correctly.
 */
TEST_CASE("Interface_printNextGuessPrompt") {
    auto interface = TestableInterface(std::make_unique<GameMock>());
    SECTION("GameNotWon") {
        interface.getGame()->wonValue = false; ///< The game is not won yet.
        StdoutCapture cap;
        interface.printNextGuessPrompt();
        auto out = cap.get();
        REQUIRE(out.find(" <- ?????") != std::string::npos);
    }
    SECTION("GameWon") {
        interface.getGame()->wonValue = true; ///< The game is won.
        StdoutCapture cap;
        interface.printNextGuessPrompt();
        auto out = cap.get();
        REQUIRE(out.empty()); ///< No prompt if the game is won.
    }
}

/**
 * @brief Tests the `printState` method of the Interface class.
 *
 * Checks if the current game state is printed correctly.
 */
TEST_CASE("Interface_printState") {
    auto interface = TestableInterface(std::make_unique<GameMock>());
    interface.m_guesses = {"apple"}; ///< Example previous guess.
    interface.m_results = {{2,1,0,1,2}}; ///< Result of the previous guess.
    interface.getGame()->wonValue = false; ///< The game is not won yet.
    StdoutCapture cap;
    interface.printState();
    auto out = cap.get();
    REQUIRE(out.find("Legend:") != std::string::npos); ///< Legend is printed.
    REQUIRE(out.find("Previous guesses:") != std::string::npos); ///< Previous guesses are printed.
    REQUIRE(out.find(" <- apple") != std::string::npos);
    REQUIRE(out.find(" -> =-.-=") != std::string::npos);
    REQUIRE(out.find(" <- ?????") != std::string::npos); ///< Prompt for the next guess.
}

/**
 * @brief Tests that formatResult handles invalid values gracefully.
 *
 * Ensures that values outside the expected range are replaced with the incorrect symbol.
 */
TEST_CASE("Interface_formatResult_InvalidValues") {
    auto interface = TestableInterface(std::make_unique<GameMock>());
    REQUIRE(interface.formatResult({-1, 3, 99, 0, 2}) == "....="); // -1,3,99 -> '.', 0->'.', 2->'='
}

/**
 * @brief Tests that printPreviousGuesses works with no guesses and with multiple guesses.
 */
TEST_CASE("Interface_printPreviousGuesses_EmptyAndMultiple") {
    auto interface = TestableInterface(std::make_unique<GameMock>());
    SECTION("EmptyGuesses") {
        StdoutCapture cap;
        interface.m_guesses.clear();
        interface.m_results.clear();
        interface.printPreviousGuesses();
        auto out = cap.get();
        REQUIRE(out.find("Previous guesses:") != std::string::npos);
    }
    SECTION("MultipleGuesses") {
        interface.m_guesses = {"apple", "abled"};
        interface.m_results = {{2,0,1,1,0}, {2,0,2,0,0}};
        StdoutCapture cap;
        interface.printPreviousGuesses();
        auto out = cap.get();
        REQUIRE(out.find(" <- apple") != std::string::npos);
        REQUIRE(out.find(" -> =.--.") != std::string::npos);
        REQUIRE(out.find(" <- abled") != std::string::npos);
        REQUIRE(out.find(" -> =.=..") != std::string::npos);
    }
}

/**
 * @brief Tests that printNextGuessPrompt prints nothing if the game is won.
 */
TEST_CASE("Interface_printNextGuessPrompt_GameWonPrintsNothing") {
    auto interface = TestableInterface(std::make_unique<GameMock>());
    interface.getGame()->wonValue = true;
    StdoutCapture cap;
    interface.printNextGuessPrompt();
    auto out = cap.get();
    REQUIRE(out.empty());
}

/**
 * @brief Tests that printLegend always prints all legend lines.
 */
TEST_CASE("Interface_printLegend_PrintsAllLines") {
    auto interface = TestableInterface(std::make_unique<GameMock>());
    StdoutCapture cap;
    interface.printLegend();
    auto out = cap.get();
    REQUIRE(out.find("Legend:") != std::string::npos);
    REQUIRE(out.find("=: Correct letter in correct position") != std::string::npos);
    REQUIRE(out.find("-: Correct letter in wrong position") != std::string::npos);
    REQUIRE(out.find(".: Incorrect letter") != std::string::npos);
}

/**
 * @brief Tests that printState prints legend, previous guesses, and next guess prompt.
 */
TEST_CASE("Interface_printState_PrintsAllSections") {
    auto interface = TestableInterface(std::make_unique<GameMock>());
    interface.m_guesses = {"apple"};
    interface.m_results = {{2,1,0,1,2}};
    interface.getGame()->wonValue = false;
    StdoutCapture cap;
    interface.printState();
    auto out = cap.get();
    REQUIRE(out.find("Legend:") != std::string::npos);
    REQUIRE(out.find("Previous guesses:") != std::string::npos);
    REQUIRE(out.find(" <- apple") != std::string::npos);
    REQUIRE(out.find(" -> =-.-=") != std::string::npos);
    REQUIRE(out.find(" <- ?????") != std::string::npos);
}
