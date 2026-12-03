#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 4
#define TOTAL_CARDS (SIZE * SIZE)
#define PAIRS (TOTAL_CARDS / 2)

/* Clears the console on Windows and Unix-like systems. */
void clearScreen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

/* Shuffles the deck using the Fisher-Yates algorithm. */
void shuffle(char cards[], int count) {
    int i;

    for (i = count - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        char temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}

/* Displays the board. Hidden cards are represented by '*'. */
void printBoard(char board[SIZE][SIZE],
                int revealed[SIZE][SIZE], int moves) {
    int row, col;

    printf("=== MEMORY MATCH ===\n");
    printf("Moves: %d\n\n", moves);

    printf("    ");
    for (col = 0; col < SIZE; col++) {
        printf(" %d  ", col + 1);
    }
    printf("\n   +---+---+---+---+\n");

    for (row = 0; row < SIZE; row++) {
        printf(" %d |", row + 1);
        for (col = 0; col < SIZE; col++) {
            if (revealed[row][col]) {
                printf(" %c |", board[row][col]);
            } else {
                printf(" * |");
            }
        }
        printf("\n   +---+---+---+---+\n");
    }
    printf("\n");
}

/* Reads one complete line and safely converts it to an integer. */
int readInteger(const char *prompt, int *number) {
    char line[100];
    char extra;
    long value;

    printf("%s", prompt);
    if (fgets(line, sizeof(line), stdin) == NULL) {
        return 0;
    }

    if (sscanf(line, " %ld %c", &value, &extra) != 1) {
        return -1;
    }

    if (value < -2147483647L - 1L || value > 2147483647L) {
        return -1;
    }

    *number = (int)value;
    return 1;
}

/* Reads and validates a card's row and column. */
int getCoordinates(int *row, int *col,
                   int revealed[SIZE][SIZE], const char *prompt) {
    char line[100];
    int inputRow, inputCol;
    char extra;

    while (1) {
        printf("%s (row col, e.g. 1 2): ", prompt);

        if (fgets(line, sizeof(line), stdin) == NULL) {
            return 0;
        }

        if (sscanf(line, " %d %d %c", &inputRow, &inputCol, &extra) != 2) {
            printf("Invalid input. Enter exactly two numbers.\n");
            continue;
        }

        if (inputRow < 1 || inputRow > SIZE ||
            inputCol < 1 || inputCol > SIZE) {
            printf("Out of bounds. Choose numbers from 1 to %d.\n", SIZE);
            continue;
        }

        *row = inputRow - 1;
        *col = inputCol - 1;

        if (revealed[*row][*col]) {
            printf("That card is already face-up. Pick another.\n");
            continue;
        }

        return 1;
    }
}

/* Shows the instructions before the player starts. */
void showInstructions(void) {
    clearScreen();
    printf("=== HOW TO PLAY ===\n");
    printf("1. The board contains 16 cards arranged in a 4 x 4 grid.\n");
    printf("2. There are 8 pairs of matching letters (A to H).\n");
    printf("3. Enter the row and column to reveal a card.\n");
    printf("4. Reveal two cards in each turn.\n");
    printf("5. Matching cards stay face-up; non-matching cards are hidden again.\n");
    printf("6. Match all 8 pairs to win. Try to finish in as few moves as possible!\n");
    printf("\nPress Enter to return to the menu...");
    (void)fgets((char[100]){0}, 100, stdin);
}

/* Runs one complete game. Returns 0 if input ends unexpectedly. */
int playGame(void) {
    const char symbols[PAIRS] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H'};
    char deck[TOTAL_CARDS];
    char board[SIZE][SIZE];
    int revealed[SIZE][SIZE] = {{0}};
    int row, col, index = 0;
    int matches = 0;
    int moves = 0;

    for (index = 0; index < PAIRS; index++) {
        deck[2 * index] = symbols[index];
        deck[2 * index + 1] = symbols[index];
    }

    shuffle(deck, TOTAL_CARDS);

    index = 0;
    for (row = 0; row < SIZE; row++) {
        for (col = 0; col < SIZE; col++) {
            board[row][col] = deck[index++];
        }
    }

    while (matches < PAIRS) {
        int row1, col1, row2, col2;

        clearScreen();
        printBoard(board, revealed, moves);

        if (!getCoordinates(&row1, &col1, revealed, "Pick first card")) {
            return 0;
        }
        revealed[row1][col1] = 1;

        clearScreen();
        printBoard(board, revealed, moves);

        if (!getCoordinates(&row2, &col2, revealed, "Pick second card")) {
            return 0;
        }
        revealed[row2][col2] = 1;

        moves++;
        clearScreen();
        printBoard(board, revealed, moves);

        if (board[row1][col1] == board[row2][col2]) {
            printf("Match found! (%c)\n", board[row1][col1]);
            matches++;
        } else {
            printf("Not a match. Memorize the cards!\n");
            revealed[row1][col1] = 0;
            revealed[row2][col2] = 0;
        }

        if (matches < PAIRS) {
            printf("\nMatched pairs: %d/%d\n", matches, PAIRS);
            printf("Press Enter to continue...");
            (void)fgets((char[100]){0}, 100, stdin);
        }
    }

    printf("\nCongratulations! You matched all pairs in %d moves!\n", moves);
    return 1;
}

int main(void) {
    int choice;
    int inputStatus;

    srand((unsigned int)time(NULL));

    while (1) {
        clearScreen();
        printf("================================\n");
        printf("         MEMORY MATCH           \n");
        printf("================================\n");
        printf("1. Start Game\n");
        printf("2. How to Play\n");
        printf("3. Exit\n\n");

        inputStatus = readInteger("Enter your choice: ", &choice);

        if (inputStatus == 0) {
            printf("\nInput ended. Exiting game.\n");
            break;
        }
        if (inputStatus == -1) {
            printf("Invalid choice. Please enter 1, 2 or 3.\n");
            printf("Press Enter to continue...");
            (void)fgets((char[100]){0}, 100, stdin);
            continue;
        }

        if (choice == 1) {
            int gameStatus = playGame();

            if (gameStatus == 0) {
                printf("\nInput ended. Returning to the menu.\n");
                break;
            }

            printf("\n1. Play Again\n");
            printf("2. Main Menu\n");
            inputStatus = readInteger("Enter your choice: ", &choice);

            if (inputStatus == 0) {
                break;
            }
            if (inputStatus == 1 && choice == 1) {
                continue;
            }
        } else if (choice == 2) {
            showInstructions();
        } else if (choice == 3) {
            printf("\nThank you for playing Memory Match. Goodbye!\n");
            break;
        } else {
            printf("Invalid choice. Please enter 1, 2 or 3.\n");
            printf("Press Enter to continue...");
            (void)fgets((char[100]){0}, 100, stdin);
        }
    }

    return 0;
}
