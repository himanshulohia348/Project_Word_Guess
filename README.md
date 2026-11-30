# Word Guessing Game

## About the Project

This is a simple word guessing game made using the C programming language. It is a two-player game. Player 1 enters a secret word, and Player 2 guesses it one letter at a time. The hidden letters are shown as underscores. Player 2 wins by guessing the whole word before making six incorrect guesses.

I made this project to practise C programming and understand how different programming concepts work together.

## Features

- Player 1 can enter the secret word.
- Player 2 guesses one letter at a time.
- Hidden letters are displayed as underscores.
- Correct guesses reveal matching letters in the word.
- The game tracks incorrect guesses and remaining chances.
- Invalid input and repeated guesses are handled.
- The game displays a win or loss message and reveals the secret word.
- Players can start another round from the menu.

## Concepts Used

While making this project, I used:

- Strings and character arrays
- Pointers
- Loops and if-else statements
- User-defined functions
- User input using `fgets()`
- String functions such as `strlen()` and `strcmp()`
- Basic input validation

Random number generation is not used because Player 1 enters the secret word.

## How to Run the Game

1. Download or clone this repository.
2. Open the project folder in VS Code or a terminal.
3. Compile the program using GCC:

   ```bash
   gcc -Wall -Wextra word_guess.c -o word_guess
   ```

4. Run the program:

   **Windows PowerShell:**
   ```powershell
   .\word_guess.exe
   ```

   **macOS or Linux:**
   ```bash
   ./word_guess
   ```

## How to Play

1. Choose **1** from the menu to start a game.
2. Player 1 enters a word made of letters only, up to 29 characters.
3. Player 2 guesses one letter at a time.
4. The game reveals correctly guessed letters and shows the remaining chances.
5. Player 2 has up to six incorrect guesses.
6. The game announces a win or loss and shows the secret word.
7. Choose **1** from the menu to play another round, or **2** to exit.

## Conclusion

This project helped me practise C programming concepts such as functions, arrays, loops, conditions, strings, and input validation by using them together in a small playable game.
