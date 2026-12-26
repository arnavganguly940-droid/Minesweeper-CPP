#include <iostream>
#include <random>
using namespace std;


// Your code starts from here -- DO NOT EDIT ANYTHING ABOVE
void reveal_neighbors(int R, int C, int **values, bool **revealed, int r, int c) {
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            int nr = r + dr;
            int nc = c + dc;

            // Check bounds and make sure we don't re-reveal what's already visible
            if (nr >= 0 && nr < R && nc >= 0 && nc < C && !revealed[nr][nc]) {
                revealed[nr][nc] = true;

                // If the neighbor we just revealed is ALSO a 0, recurse from there!
                if (values[nr][nc] == 0) {
                    reveal_neighbors(R, C, values, revealed, nr, nc);
                }
            }
        }
    }
}



// Your code ends here -- DO NOT EDIT ANYTHING BELOW

void update_values(int R, int C, int **bomb, int **values) {
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            // If the current cell is a bomb, we don't need to calculate a number for it
            if (bomb[i][j] == -1) {
                values[i][j] = -1;
                continue;
            }

            values[i][j] = 0; // Initialize count

            // Loop through all 8 neighbors using offsets
            for (int dr = -1; dr <= 1; dr++) {
                for (int dc = -1; dc <= 1; dc++) {
                    // Skip the case where dr=0 and dc=0 (the current cell itself)
                    if (dr == 0 && dc == 0) continue;

                    int ni = i + dr; // Neighbor row
                    int nj = j + dc; // Neighbor column

                    // Boundary check: is the neighbor inside the board?
                    if (ni >= 0 && ni < R && nj >= 0 && nj < C) {
                        if (bomb[ni][nj] == -1) {
                            values[i][j]++;
                        }
                    }
                }
            }
        }
    }
}


    // Your code ends here -- DO NOT EDIT ANYTHING BELOW


bool reveal_on_click(int R, int C, int **values, bool **revealed, int cr, int cc) {
    // 1. If already revealed or out of bounds, nothing happens
    if (cr < 0 || cr >= R || cc < 0 || cc >= C || revealed[cr][cc]) {
        return false;
    }

    // 2. Mark the clicked cell as revealed immediately
    revealed[cr][cc] = true;

    // 3. If it's a MINE, the game ends (Loss)
    if (values[cr][cc] == -1) {
        return true;
    }

    // 4. ONLY if it's a ZERO, we start the recursive "spreading"
    if (values[cr][cc] == 0) {
        reveal_neighbors(R, C, values, revealed, cr, cc);
    }

    // 5. Final Win Check: Is every safe cell revealed?
    for (int i = 0; i < R; i++) {
        for (int j = 0; j < C; j++) {
            // If there's a safe cell (not -1) that is still hidden, game continues
            if (values[i][j] != -1 && !revealed[i][j]) {
                return false;
            }
        }
    }

    return true; // If we get here, every safe cell is revealed (Win!)
}
void print_board(int R, int C, int **values, bool **revealed)
{
    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            if (!revealed[i][j])
                cout << '#';
            else if (values[i][j] == -1)
                cout << '*';
            else if (values[i][j] == 0)
                cout << '.';
            else
                cout << values[i][j];
            if (j < C - 1)
                cout << ' ';
        }
        cout << endl;
    }
    cout << endl;
}

int main()
{
    char mode;
    int R, C;
    cin >> mode >> R >> C;

    int bomb[R][C];
    int values[R][C];
    bool revealed[R][C];

    int *bomb_ptrs[R];
    int *values_ptrs[R];
    bool *revealed_ptrs[R];

    for (int i = 0; i < R; i++)
    {
        bomb_ptrs[i] = bomb[i];
        values_ptrs[i] = values[i];
        revealed_ptrs[i] = revealed[i];
        for (int j = 0; j < C; j++)
        {
            bomb[i][j] = 0;
            values[i][j] = 0;
            revealed[i][j] = false;
        }
    }

    int k = (R * C * 2) / 10;

    if (mode == 't')
    {
        int k_read;
        cin >> k_read;
        for (int idx = 0; idx < k_read; idx++)
        {
            int r, c;
            cin >> r >> c;
            if (r >= 0 && r < R && c >= 0 && c < C)
                bomb[r][c] = -1;
        }
    }
    else
    {
        random_device rd;
        mt19937 rng(rd());
        uniform_int_distribution<int> distR(0, R - 1);
        uniform_int_distribution<int> distC(0, C - 1);
        int placed = 0;
        while (placed < k)
        {
            int r = distR(rng);
            int c = distC(rng);
            if (bomb[r][c] == -1)
                continue;
            bomb[r][c] = -1;
            placed++;
        }
    }

    update_values(R, C, (int **)bomb_ptrs, (int **)values_ptrs);

    while (true)
    {
        print_board(R, C, (int **)values_ptrs, (bool **)revealed_ptrs);
        int cr, cc;
        cin >> cr >> cc;
        bool end = reveal_on_click(R, C, (int **)values_ptrs, (bool **)revealed_ptrs, cr, cc);
        if (end)
        {
            print_board(R, C, (int **)values_ptrs, (bool **)revealed_ptrs);
            for (int y = 0; y < R; y++)
                for (int x = 0; x < C; x++)
                    revealed[y][x] = true;
            cout << "Here is the final board" << endl;
            print_board(R, C, (int **)values_ptrs, (bool **)revealed_ptrs);
            cout << "End" << endl;
            break;
        }
    }

    return 0;
}
