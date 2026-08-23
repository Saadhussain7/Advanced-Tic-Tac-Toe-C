#include <stdio.h>
#include <string.h>

#define MAX_PLAYERS 50
#define NAME_LEN 50

struct Player {
    char name[NAME_LEN];
    int wins;
    int losses;
    int draws;
};

void showMainMenu(void);
int getMenuChoice(void);
void clearInputBuffer(void);
void getNameFromUser(char name[], const char prompt[]);

int loadPlayers(struct Player players[]);
void savePlayers(struct Player players[], int count);
int findPlayer(struct Player players[], int count, char name[]);
int registerPlayer(struct Player players[], int *count, char name[]);
void updateResult(struct Player players[], int count, char name[], char result);
void showScoreboard(struct Player players[], int count);
void resetScores(struct Player players[], int count);

void logHistory(char p1[], char p2[], char resultLine[]);
void showHistory(void);

void initBoard(char board[3][3]);
void printBoard(char board[3][3]);
int isValidChoice(char board[3][3], int choice);
void markBoard(char board[3][3], int choice, char symbol);
char checkWinner(char board[3][3]);
int isBoardFull(char board[3][3]);

int findWinningMove(char board[3][3], char symbol);
int computerDecideMove(char board[3][3]);

void playPvP(struct Player players[], int *count);
void playPvC(struct Player players[], int *count);

int main(void) {
    struct Player players[MAX_PLAYERS];
    int playerCount = loadPlayers(players);
    int choice;
    int running = 1;

    printf("=====================================\n");
    printf("      ADVANCED TIC TAC TOE GAME\n");
    printf("=====================================\n");

    while (running) {
        showMainMenu();
        choice = getMenuChoice();

        switch (choice) {
            case 1:
                playPvP(players, &playerCount);
                break;
            case 2:
                playPvC(players, &playerCount);
                break;
            case 3:
                showScoreboard(players, playerCount);
                break;
            case 4:
                showHistory();
                break;
            case 5:
                resetScores(players, playerCount);
                break;
            case 6:
                savePlayers(players, playerCount);
                printf("\nData saved. Goodbye!\n");
                running = 0;
                break;
            default:
                printf("\nInvalid choice. Enter 1-6.\n");
        }
    }

    return 0;
}

void showMainMenu(void) {
    printf("TEST MENU\n");
    printf("\n-------------------------------------\n");
    printf("              MAIN MENU\n");
    printf("-------------------------------------\n");
    printf("[1]  Player vs Player\n");
    printf("[2]  Player vs Computer\n");
    printf("[3]  View Scoreboard\n");
    printf("[4]  View Game History\n");
    printf("[5]  Reset Scores\n");
    printf("[6]  Exit\n");
    printf("-------------------------------------\n");
}


int getMenuChoice(void) {
    int choice;
    int result;

    printf("Enter your choice (1-6): ");
    result = scanf("%d", &choice);

    while (result != 1) {
        if (result == EOF)
            return 6;

        clearInputBuffer();
        printf("Invalid input. Enter a number (1-6): ");
        result = scanf("%d", &choice);
    }

    clearInputBuffer();
    return choice;
}

void clearInputBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

void getNameFromUser(char name[], const char prompt[]) {
    while (1) {
        int len;

        printf("%s", prompt);

        if (fgets(name, NAME_LEN, stdin) == NULL) {
            strcpy(name, "Player");
            return;
        }

        len = (int)strlen(name);

        if (len > 0 && name[len - 1] == '\n') {
            name[len - 1] = '\0';
            len--;
        }

        if (len == 0) {
            printf("Name cannot be empty. Try again.\n");
        } else {
            return;
        }
    }
}

int loadPlayers(struct Player players[]) {
    FILE *fp = fopen("scores.txt", "r");
    int count = 0;

    if (fp == NULL)
        return 0;

    while (count < MAX_PLAYERS &&
           fscanf(fp, " %49[^\t\n|] | %d %d %d",
                  players[count].name,
                  &players[count].wins,
                  &players[count].losses,
                  &players[count].draws) == 4) {
        count++;
    }

    fclose(fp);
    return count;
}

void savePlayers(struct Player players[], int count) {
    FILE *fp = fopen("scores.txt", "w");
    int i;

    if (fp == NULL) {
        printf("Error: could not save scores.txt\n");
        return;
    }

    for (i = 0; i < count; i++) {
        fprintf(fp, "%s | %d %d %d\n",
                players[i].name,
                players[i].wins,
                players[i].losses,
                players[i].draws);
    }

    fclose(fp);
}

int findPlayer(struct Player players[], int count, char name[]) {
    int i;

    for (i = 0; i < count; i++) {
        if (strcmp(players[i].name, name) == 0)
            return i;
    }

    return -1;
}

int registerPlayer(struct Player players[], int *count, char name[]) {
    int index = findPlayer(players, *count, name);

    if (index != -1)
        return index;

    if (*count >= MAX_PLAYERS) {
        printf("Player storage is full.\n");
        return -1;
    }

    strcpy(players[*count].name, name);
    players[*count].wins = 0;
    players[*count].losses = 0;
    players[*count].draws = 0;

    index = *count;
    (*count)++;

    return index;
}

void updateResult(struct Player players[], int count, char name[], char result) {
    int index = findPlayer(players, count, name);

    if (index == -1)
        return;

    if (result == 'W')
        players[index].wins++;
    else if (result == 'L')
        players[index].losses++;
    else if (result == 'D')
        players[index].draws++;
}

void showScoreboard(struct Player players[], int count) {
    int i;

    printf("\n===================== SCOREBOARD =====================\n");

    if (count == 0) {
        printf("No players found yet. Play a game first!\n");
    } else {
        printf("%-25s %-8s %-8s %-8s\n", "Name", "Wins", "Losses", "Draws");
        printf("-------------------------------------------------------\n");

        for (i = 0; i < count; i++) {
            printf("%-25s %-8d %-8d %-8d\n",
                   players[i].name,
                   players[i].wins,
                   players[i].losses,
                   players[i].draws);
        }
    }

    printf("=======================================================\n");
}

void resetScores(struct Player players[], int count) {
    int i;
    char confirm;

    printf("\nReset all scores? (y/n): ");

    if (scanf(" %c", &confirm) != 1)
        confirm = 'n';

    clearInputBuffer();

    if (confirm == 'y' || confirm == 'Y') {
        for (i = 0; i < count; i++) {
            players[i].wins = 0;
            players[i].losses = 0;
            players[i].draws = 0;
        }

        savePlayers(players, count);
        printf("All scores have been reset.\n");
    } else {
        printf("Reset cancelled.\n");
    }
}

void logHistory(char p1[], char p2[], char resultLine[]) {
    FILE *fp = fopen("history.txt", "a");

    if (fp == NULL) {
        printf("Error: could not save game history.\n");
        return;
    }

    fprintf(fp, "%s vs %s -> %s\n", p1, p2, resultLine);
    fclose(fp);
}

void showHistory(void) {
    FILE *fp = fopen("history.txt", "r");
    char line[250];
    int lineNumber = 1;

    printf("\n===================== GAME HISTORY =====================\n");

    if (fp == NULL) {
        printf("No game history found yet. Play a game first!\n");
        printf("=========================================================\n");
        return;
    }

    while (fgets(line, sizeof(line), fp) != NULL) {
        printf("%d. %s", lineNumber, line);
        lineNumber++;
    }

    fclose(fp);
    printf("=========================================================\n");
}

void initBoard(char board[3][3]) {
    int row, col;
    int number = 1;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            board[row][col] = (char)('0' + number);
            number++;
        }
    }
}

void printBoard(char board[3][3]) {
    int row, col;

    printf("\n");
    for (row = 0; row < 3; row++) {
        printf(" ");
        for (col = 0; col < 3; col++) {
            printf(" %c ", board[row][col]);
            if (col < 2)
                printf("|");
        }

        printf("\n");

        if (row < 2)
            printf(" ---+---+---\n");
    }

    printf("\n");
}

int isValidChoice(char board[3][3], int choice) {
    int row, col;

    if (choice < 1 || choice > 9)
        return 0;

    row = (choice - 1) / 3;
    col = (choice - 1) % 3;

    if (board[row][col] == 'X' || board[row][col] == 'O')
        return 0;

    return 1;
}

void markBoard(char board[3][3], int choice, char symbol) {
    int row = (choice - 1) / 3;
    int col = (choice - 1) % 3;

    board[row][col] = symbol;
}

char checkWinner(char board[3][3]) {
    int i;

    for (i = 0; i < 3; i++) {
        if (board[i][0] == board[i][1] &&
            board[i][1] == board[i][2] &&
            (board[i][0] == 'X' || board[i][0] == 'O')) {
            return board[i][0];
        }
    }

    for (i = 0; i < 3; i++) {
        if (board[0][i] == board[1][i] &&
            board[1][i] == board[2][i] &&
            (board[0][i] == 'X' || board[0][i] == 'O')) {
            return board[0][i];
        }
    }

    if (board[0][0] == board[1][1] &&
        board[1][1] == board[2][2] &&
        (board[0][0] == 'X' || board[0][0] == 'O')) {
        return board[0][0];
    }

    if (board[0][2] == board[1][1] &&
        board[1][1] == board[2][0] &&
        (board[0][2] == 'X' || board[0][2] == 'O')) {
        return board[0][2];
    }

    return ' ';
}

int isBoardFull(char board[3][3]) {
    int row, col;

    for (row = 0; row < 3; row++) {
        for (col = 0; col < 3; col++) {
            if (board[row][col] != 'X' && board[row][col] != 'O')
                return 0;
        }
    }

    return 1;
}

int findWinningMove(char board[3][3], char symbol) {
    int choice;
    int row, col;
    char backup;

    for (choice = 1; choice <= 9; choice++) {
        if (isValidChoice(board, choice)) {
            row = (choice - 1) / 3;
            col = (choice - 1) % 3;

            backup = board[row][col];
            board[row][col] = symbol;

            if (checkWinner(board) == symbol) {
                board[row][col] = backup;
                return choice;
            }

            board[row][col] = backup;
        }
    }

    return 0;
}

int computerDecideMove(char board[3][3]) {
    int move;

    move = findWinningMove(board, 'O');
    if (move != 0)
        return move;

    move = findWinningMove(board, 'X');
    if (move != 0)
        return move;

    /* Prefer center, then corners, then sides. */
    if (isValidChoice(board, 5))
        return 5;

    if (isValidChoice(board, 1))
        return 1;
    if (isValidChoice(board, 3))
        return 3;
    if (isValidChoice(board, 7))
        return 7;
    if (isValidChoice(board, 9))
        return 9;

    for (move = 2; move <= 8; move += 2) {
        if (isValidChoice(board, move))
            return move;
    }

    for (move = 1; move <= 9; move++) {
        if (isValidChoice(board, move))
            return move;
    }

    return 0;
}

void playPvP(struct Player players[], int *count) {
    char board[3][3];
    char name1[NAME_LEN], name2[NAME_LEN];
    char currentSymbol, winner;
    int choice, result, playAgain = 1;

    printf("\n----- PLAYER VS PLAYER -----\n");

    getNameFromUser(name1, "Enter name for Player 1 (X): ");
    getNameFromUser(name2, "Enter name for Player 2 (O): ");

    registerPlayer(players, count, name1);
    registerPlayer(players, count, name2);

    while (playAgain == 1) {
        int gameOver = 0;

        initBoard(board);
        currentSymbol = 'X';

        while (!gameOver) {
            printBoard(board);

            if (currentSymbol == 'X')
                printf("%s's turn (X). Choose a cell (1-9): ", name1);
            else
                printf("%s's turn (O). Choose a cell (1-9): ", name2);

            result = scanf("%d", &choice);
            clearInputBuffer();

            if (result == EOF) {
                savePlayers(players, *count);
                return;
            }

            if (result != 1 || !isValidChoice(board, choice)) {
                printf("Invalid move! Choose an empty cell from 1 to 9.\n");
                continue;
            }

            markBoard(board, choice, currentSymbol);
            winner = checkWinner(board);

            if (winner != ' ') {
                printBoard(board);
                gameOver = 1;

                if (winner == 'X') {
                    printf("Congratulations %s! You win!\n", name1);
                    updateResult(players, *count, name1, 'W');
                    updateResult(players, *count, name2, 'L');
                    logHistory(name1, name2, "Player 1 (X) Won");
                } else {
                    printf("Congratulations %s! You win!\n", name2);
                    updateResult(players, *count, name2, 'W');
                    updateResult(players, *count, name1, 'L');
                    logHistory(name1, name2, "Player 2 (O) Won");
                }
            } else if (isBoardFull(board)) {
                printBoard(board);
                printf("It's a draw!\n");
                updateResult(players, *count, name1, 'D');
                updateResult(players, *count, name2, 'D');
                logHistory(name1, name2, "Draw");
                gameOver = 1;
            } else {
                currentSymbol = (currentSymbol == 'X') ? 'O' : 'X';
            }
        }

        savePlayers(players, *count);

        printf("\nPlay another round? (1 = Yes, 0 = No): ");
        if (scanf("%d", &playAgain) != 1)
            playAgain = 0;

        clearInputBuffer();
    }
}

void playPvC(struct Player players[], int *count) {
    char board[3][3];
    char name1[NAME_LEN];
    char winner;
    int choice, result, playAgain = 1;

    printf("\n----- PLAYER VS COMPUTER -----\n");
    getNameFromUser(name1, "Enter your name (X): ");
    printf("You are X. Computer is O.\n");

    registerPlayer(players, count, name1);

    while (playAgain == 1) {
        int gameOver = 0;

        initBoard(board);

        while (!gameOver) {
            printBoard(board);

            printf("%s's turn (X). Choose a cell (1-9): ", name1);

            result = scanf("%d", &choice);
            clearInputBuffer();

            if (result == EOF) {
                savePlayers(players, *count);
                return;
            }

            if (result != 1 || !isValidChoice(board, choice)) {
                printf("Invalid move! Choose an empty cell from 1 to 9.\n");
                continue;
            }

            markBoard(board, choice, 'X');
            winner = checkWinner(board);

            if (winner != ' ') {
                printBoard(board);
                printf("Congratulations %s! You win!\n", name1);
                updateResult(players, *count, name1, 'W');
                logHistory(name1, "Computer", "Player Won");
                gameOver = 1;
                break;
            }

            if (isBoardFull(board)) {
                printBoard(board);
                printf("It's a draw!\n");
                updateResult(players, *count, name1, 'D');
                logHistory(name1, "Computer", "Draw");
                gameOver = 1;
                break;
            }

            choice = computerDecideMove(board);
            markBoard(board, choice, 'O');

            printf("Computer chooses cell %d.\n", choice);

            winner = checkWinner(board);

            if (winner != ' ') {
                printBoard(board);
                printf("Computer wins! Better luck next time, %s.\n", name1);
                updateResult(players, *count, name1, 'L');
                logHistory(name1, "Computer", "Computer Won");
                gameOver = 1;
            } else if (isBoardFull(board)) {
                printBoard(board);
                printf("It's a draw!\n");
                updateResult(players, *count, name1, 'D');
                logHistory(name1, "Computer", "Draw");
                gameOver = 1;
            }
        }

        savePlayers(players, *count);

        printf("\nPlay another round? (1 = Yes, 0 = No): ");
        if (scanf("%d", &playAgain) != 1)
            playAgain = 0;

        clearInputBuffer();
    }
}
