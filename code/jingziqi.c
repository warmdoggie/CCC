#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define EMPTY 0
#define PLAYER_X 1
#define PLAYER_O 2

int board[3][3] = {{EMPTY, EMPTY, EMPTY},
                   {EMPTY, EMPTY, EMPTY},
                   {EMPTY, EMPTY, EMPTY}};

int min(int a, int b)
{
    return a < b ? a : b;
}

int max(int a, int b)
{
    return a > b ? a : b;
}

int is_winner(int player)
{
    // 检查行
    for (int i = 0; i < 3; i++)
    {
        if (board[i][0] == player && board[i][1] == player && board[i][2] == player)
        {
            return 1;
        }
    }

    // 检查列
    for (int j = 0; j < 3; j++)
    {
        if (board[0][j] == player && board[1][j] == player && board[2][j] == player)
        {
            return 1;
        }
    }

    // 检查对角线
    if (board[0][0] == player && board[1][1] == player && board[2][2] == player)
    {
        return 1;
    }

    if (board[0][2] == player && board[1][1] == player && board[2][0] == player)
    {
        return 1;
    }

    return 0;
}

int is_draw()
{
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == EMPTY)
            {
                return 0; // 游戏不是平局
            }
        }
    }
    return 1; // 游戏平局
}

int evaluate()
{
    if (is_winner(PLAYER_X))
    {
        return 10;
    }
    else if (is_winner(PLAYER_O))
    {
        return -10;
    }
    else
    {
        return 0;
    }
}

// Alpha-Beta剪枝算法的Minimax函数
int minimax(int depth, int is_max)
{
    int score = evaluate();

    // 如果当前局面已经终止，返回局面的评分
    if (score == 10)
    {
        return score - depth; // 减去深度以鼓励更快的胜利
    }
    if (score == -10)
    {
        return score + depth; // 加上深度以鼓励更快的失败
    }
    if (is_draw())
    {
        return 0; // 平局的评分为0
    }

    if (is_max)
    {
        int best = -1000; // 初始化为负无穷，因为我们在寻找最大值
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] == EMPTY)
                {
                    board[i][j] = PLAYER_X;
                    int move_val = minimax(depth + 1, 0); // 切换到Min层
                    board[i][j] = EMPTY;

                    // 在Max层寻找最大值
                    if (move_val > best)
                    {
                        best = move_val;
                    }
                }
            }
        }
        return best;
    }
    else
    {
        int best = 1000; // 初始化为正无穷，因为我们在寻找最小值
        for (int i = 0; i < 3; i++)
        {
            for (int j = 0; j < 3; j++)
            {
                if (board[i][j] == EMPTY)
                {
                    board[i][j] = PLAYER_O;
                    int move_val = minimax(depth + 1, 1); // 切换到Max层
                    board[i][j] = EMPTY;

                    // 在Min层寻找最小值
                    if (move_val < best)
                    {
                        best = move_val;
                    }
                }
            }
        }
        return best;
    }
}

void make_best_move()
{
    int best_val = 1000; // 初始化为一个较大的值，因为我们在寻找最小值
    int best_row = -1;
    int best_col = -1;
    int random_move = 0;
    srand(time(NULL));

    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == EMPTY)
            {
                board[i][j] = PLAYER_X;
                int move_val = minimax(0, 0);
                board[i][j] = EMPTY;

                // 寻找最小值，并在相同值中引入随机性
                if (move_val < best_val)
                {
                    best_row = i;
                    best_col = j;
                    best_val = move_val;
                    random_move = 0;
                }
                else if (move_val == best_val)
                {
                    if (rand() % (random_move + 1) == 0)
                    {
                        best_row = i;
                        best_col = j;
                    }
                    random_move++;
                }
            }
        }
    }

    if (best_row != -1 && best_col != -1)
    {
        board[best_row][best_col] = PLAYER_X;
    }
}

void print_board()
{
    printf("\n");
    for (int i = 0; i < 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            if (board[i][j] == EMPTY)
            {
                printf(" ");
            }
            else if (board[i][j] == PLAYER_X)
            {
                printf("X");
            }
            else
            {
                printf("O");
            }

            if (j < 2)
            {
                printf(" |");
            }
        }

        printf("\n");
        if (i < 2)
        {
            printf("——|——|——\n");
        }
    }
    printf("\n");
}

int main()
{
    int player_turn = PLAYER_X;
    int game_over = 0;

    printf("欢迎来到井字棋游戏!\n");

    while (!game_over)
    {
        print_board();

        if (player_turn == PLAYER_X)
        {
            make_best_move();
        }
        else
        {
            int row, col;
            printf("请输入您的下棋位置（行和列）：");
            scanf("%d %d", &row, &col);

            if (row < 0 || row >= 3 || col < 0 || col >= 3 || board[row][col] != EMPTY)
            {
                printf("无效的位置，请重试。\n");
                continue;
            }

            board[row][col] = PLAYER_O;
        }

        if (is_winner(player_turn))
        {
            print_board();
            printf("玩家 %s 胜利!\n", (player_turn == PLAYER_X) ? "X" : "O");
            game_over = 1;
        }
        else if (is_draw())
        {
            print_board();
            printf("平局!\n");
            game_over = 1;
        }

        player_turn = (player_turn == PLAYER_X) ? PLAYER_O : PLAYER_X;
    }

    return 0;
}
