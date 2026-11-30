#include <ctype.h>
#include <stdio.h>
#include <string.h>

#define MAX_WORD_LENGTH 30
#define MAX_ATTEMPTS 6

/* Read one line of input and remove its newline. */
int read_line(char text[], int size)
{
    int length;

    if (fgets(text, size, stdin) == NULL) {
        return 0;
    }

    length = (int)strlen(text);
    if (length > 0 && text[length - 1] == '\n') {
        text[length - 1] = '\0';
    } else {
        int ch = getchar();
        if (ch != '\n' && ch != EOF) {
            while (ch != '\n' && ch != EOF) {
                ch = getchar();
            }
            text[0] = '\0';
        }
    }

    return 1;
}

/* Display guessed letters and underscores for hidden letters. */
void show_word(const char *word, const int revealed[])
{
    int i;

    printf("\nWord: ");
    for (i = 0; word[i] != '\0'; i++) {
        if (revealed[i]) {
            printf("%c ", word[i]);
        } else {
            printf("_ ");
        }
    }
    printf("\n");
}

/* Ask Player 1 for a valid word made only of letters. */
int get_secret_word(char word[])
{
    int i;
    int valid;

    while (1) {
        printf("Player 1, enter a word (letters only, up to %d characters): ",
               MAX_WORD_LENGTH - 1);

        if (!read_line(word, MAX_WORD_LENGTH)) {
            return 0;
        }

        if (word[0] == '\0') {
            printf("The word cannot be empty. Please try again.\n");
            continue;
        }

        valid = 1;
        for (i = 0; word[i] != '\0'; i++) {
            if (tolower((unsigned char)word[i]) < 'a' ||
                tolower((unsigned char)word[i]) > 'z') {
                valid = 0;
                break;
            }
            word[i] = (char)tolower((unsigned char)word[i]);
        }

        if (!valid) {
            printf("Use letters only, with no spaces or numbers. Try again.\n");
            continue;
        }

        return 1;
    }
}

/* Run one round. Return 1 for a win, 0 for a loss, and -1 for input error. */
int play_game(const char *word)
{
    char guessed_letters[26] = {0};
    int revealed[MAX_WORD_LENGTH] = {0};
    int word_length = (int)strlen(word);
    int correct_letters = 0;
    int wrong_guesses = 0;

    printf("\nPlayer 2, guess the word one letter at a time.\n");
    printf("You have %d incorrect guesses.\n", MAX_ATTEMPTS);

    while (wrong_guesses < MAX_ATTEMPTS && correct_letters < word_length) {
        char input[100];
        char guess;
        int i;
        int found = 0;

        show_word(word, revealed);
        printf("Incorrect guesses: %d | Chances left: %d\n",
               wrong_guesses, MAX_ATTEMPTS - wrong_guesses);
        printf("Enter one letter: ");

        if (!read_line(input, sizeof(input))) {
            return -1;
        }

        if (strlen(input) != 1 ||
            tolower((unsigned char)input[0]) < 'a' ||
            tolower((unsigned char)input[0]) > 'z') {
            printf("Please enter exactly one letter.\n");
            continue;
        }

        guess = (char)tolower((unsigned char)input[0]);
        if (guessed_letters[guess - 'a']) {
            printf("You already guessed '%c'. Choose another letter.\n", guess);
            continue;
        }
        guessed_letters[guess - 'a'] = 1;

        for (i = 0; i < word_length; i++) {
            if (word[i] == guess) {
                revealed[i] = 1;
                correct_letters++;
                found = 1;
            }
        }

        if (found) {
            printf("Correct guess!\n");
        } else {
            wrong_guesses++;
            printf("That letter is not in the word.\n");
        }
    }

    show_word(word, revealed);
    if (correct_letters == word_length) {
        printf("You win! The word was: %s\n", word);
        return 1;
    }

    printf("You lose. The correct word was: %s\n", word);
    return 0;
}

int main(void)
{
    char choice[20];
    char secret_word[MAX_WORD_LENGTH];

    printf("=== WORD GUESSING GAME ===\n");

    while (1) {
        printf("\nMenu\n");
        printf("1. Start a new game\n");
        printf("2. Exit\n");
        printf("Choose an option: ");

        if (!read_line(choice, sizeof(choice))) {
            printf("\nInput ended. Goodbye!\n");
            return 0;
        }

        if (strcmp(choice, "1") == 0) {
            int result;

            if (!get_secret_word(secret_word)) {
                printf("\nInput ended. Goodbye!\n");
                return 0;
            }

            result = play_game(secret_word);
            if (result == -1) {
                printf("\nInput ended. Goodbye!\n");
                return 0;
            }

            printf("\nRound finished. Choose Start a new game to play again.\n");
        } else if (strcmp(choice, "2") == 0) {
            printf("Thanks for playing. Goodbye!\n");
            return 0;
        } else {
            printf("Invalid menu choice. Enter 1 or 2.\n");
        }
    }
}
