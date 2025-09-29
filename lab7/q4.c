#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/ipc.h>
#include <sys/shm.h>

#define KEY ((key_t)5678)

struct game {
    int turn, winner;
    char board[9]; // Using a 1D array for simplicity
};

// Returns 0=ongoing, 1=P1(X) wins, 2=P2(O) wins, 3=draw
int check_winner(char *b) {
    int wins[8][3] = {{0,1,2},{3,4,5},{6,7,8},{0,3,6},{1,4,7},{2,5,8},{0,4,8},{2,4,6}};
    for (int i=0; i<8; i++) {
        if (b[wins[i][0]] != ' ' && b[wins[i][0]] == b[wins[i][1]] && b[wins[i][1]] == b[wins[i][2]])
            return (b[wins[i][0]] == 'X') ? 1 : 2;
    }
    for (int i=0; i<9; i++) if (b[i] == ' ') return 0; // Game is not over
    return 3; // It's a draw
}

int main(int argc, char *argv[]) {
    if (argc != 2) { printf("Usage: %s 1|2\n", argv[0]); return 1; }
    
    int player = atoi(argv[1]);
    char mark = (player == 1) ? 'X' : 'O';
    int shmid = shmget(KEY, sizeof(struct game), 0666 | IPC_CREAT);
    struct game *game = (struct game *)shmat(shmid, NULL, 0);

    if (player == 1 && game->turn == 0) { // Player 1 initializes the game on first run
        game->turn = 1; game->winner = 0;
        for (int i=0; i<9; i++) game->board[i] = ' ';
    }
    
    while (game->winner == 0) {
        if (game->turn == player) {
            printf("\nBoard:\n %c | %c | %c \n---|---|---\n %c | %c | %c \n---|---|---\n %c | %c | %c \n",
                   game->board[0],game->board[1],game->board[2],game->board[3],game->board[4],
                   game->board[5],game->board[6],game->board[7],game->board[8]);
            int move;
            do {
                printf("Player %d (%c), enter move (0-8): ", player, mark);
                scanf("%d", &move);
            } while (move < 0 || move > 8 || game->board[move] != ' ');
            game->board[move] = mark;
            game->winner = check_winner(game->board);
            game->turn = (player == 1) ? 2 : 1;
        } else {
            printf("Waiting for other player...\n");
            while (game->turn != player && game->winner == 0) sleep(1);
        }
    }

    printf("\nFinal Board:\n %c | %c | %c \n---|---|---\n %c | %c | %c \n---|---|---\n %c | %c | %c \n",
           game->board[0],game->board[1],game->board[2],game->board[3],game->board[4],
           game->board[5],game->board[6],game->board[7],game->board[8]);
           
    if (game->winner == player) printf("You win!\n");
    else if (game->winner == 3) printf("It's a draw!\n");
    else printf("You lose!\n");
    
    shmdt(game);
    if (player == 1) shmctl(shmid, IPC_RMID, NULL); // Player 1 cleans up

    return 0;
}
