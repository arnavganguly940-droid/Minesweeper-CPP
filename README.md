# Minesweeper Game

## Question:

We want to implement the minesweeper game in C++. It is played on a 2D grid of cells. The complete grid is initially hidden. There are a few cells in the grid which contain mines or bombs. In this game, you get to reveal a cell every move.

Let us treat the grid as a 2D array. Let number of cells be A. There will be floor(A\*0.2) bombs in the grid (20% of the grid is filled with bombs) while playing. These will be randomly generated.

Let us denote bombs with -1. This is fine since all other numbers in our grid will be non-negative (as you will see soon).

Now, every cell has a number associated with it. It is either -1 for a bomb or it represents the number of neighbours of each cell adjacent to a bomb.

Adjacency here is defined by 8-way adjacency. It considers all 8 directions including diagonal adjacency.

For example,

<img src="images/image2.png" alt="board-hidden" width="25%" />

The cell in the centre has 4 bombs adjacent to it (top, right, bottom-right diagonal, bottom-left diagonal). Hence, it has the value 4.

So, given a grid of bombs, you can easily evaluate the value of every cell in the grid. That is the first function you will design.

## Function 1:

Write a function `void update_values(int R, int C, int **bomb, int **values);`

Given all the bomb locations in a grid with R rows and C columns, indicated by -1 in the proper locations (in `bomb`), you must fill the numeric values (in `values`) using 8 adjacency as detailed above. `bomb` is a 2D array with -1 in the coordinates containing the bombs. You need to update the array values with the values of all cells calculated as mentioned above (in the range 0-8).

Fill all the values (including -1 in the bomb locations) in the values grid (also of the same dimension).

Now that we have the values, the board at the start is completely hidden.

![board-hidden](images/image3.png)

We use a 2D array to indicate this of the same dimension with a Boolean value in every cell. A value of false indicates it is hidden, a value of true indicates it is visible. Let us call this array “revealed”.

The player gets to click a cell (indicated by the coordinates of the cell (y,x) or (row, column)). There are 2 cases:

1. If the cell is a bomb, your function must return true and reveal the bomb in the coordinates (simply mark it true in the revealed 2D array).
2. If the cell is not a bomb and a non-zero value, your function must return false and mark the cell as revealed.

However, if the clicked cell is not a bomb and a zero value, you must “expand” from that coordinate and reveal all neighbouring coordinates until you hit all non-zero values on the edges. The example may make it clearer.

An example for the 0 scenario,

Initial

![initial-hidden](images/image4.png)

Everything in revealed is false.

After clicking y=0, x = 7 (top corner). The cell value was 0. The neighbouring cells were also 0. The neighbours of the neighbouring cells were also 0 (and so on until you hit non zero values). All such cells are marked as visible.

![after-click](images/image5.png)

All those cells are marked true in revealed.

(blank cells are 0 in this image, this is after a single function call/click)

Note that you consider full 8 adjacency while expanding. For example, for every 0 cell, check top, bottom, left, right and all the diagonals. If they are zero, they must be marked revealed in the same function call.

This is applicable only for 0 cells. If the click is on a non-zero cell, you simply need to reveal that specific cell.

## Function 2:

Write a function `bool reveal_on_click(int R, int C, int **values, bool **revealed, int cr, int cc);`

The function must take a board state as 2 2D arrays of integers of R rows and C columns.
`values` stores all the integer value of each cell in the board.
`revealed` stores a Boolean for if the user can see a cell (`true` for yes, `false` for no). `cr` and `cc` represent the clicked row and clicked column.

You need to implement the above-mentioned logic to modify the `revealed` 2D array and set the values to `true` given a user click coordinate.

If it is already revealed, do not modify anything and simply return `false`.
Do not modify the `values` array (or you will get wrong values from the next iteration).

The function returns a boolean. If the game has ended due to clicking a bomb or due to all non-bomb cells being revealed, you must return `true`. If the game has not ended, please return `false`. The main function will use this to determine if the game is completed.

Returning the incorrect boolean (especially always `true`) may lead your game to get stuck in an infinite loop/cause other issues.

## Main Program:

This program will be provided to you.

It initially reads the game mode (playing or testing) and then reads the dimensions of the board (R and C).

There are 2 modes.

- Playing mode activated on first input `1`. It will randomly generate 20% of the board cells with bombs, update the bomb cells with `-1` in the randomly generated coordinates.
- Testing mode activated on first input `t` will request `K` (another input) inputs for updating the locations of the bombs on the board and fill them with `-1` in the bomb array. It is activated on input `t`.

It will then update the values by calling your first function and then start a game loop asking for input click coordinates. It will then display the board appropriately calling your second function every iteration until the game ends. Bombs will be output with `*` and 0s will be output with `.`

## Input:

Feel free to look at the code in `minesweeper.cpp`. We will be testing the code exclusively with the testing mode. You can use playing mode to test it yourself.

Hence the first line will be `t` (to trigger test mode).
The second line will be 2 integers representing dimensions of the board `R` and `C`.
The third line will be the integer `K` representing the number of bombs.
The fourth line will have `2*K` space separated integers representing `K` pairs of row and column coordinates for the bombs.
The inputs in each line after this will provide 2 space separated integers representing the click coordinates (in the format `Row_coordinate Column_coordinate`).

For example,

```
t
2 2
1
0 0
0 1 1 0 1 1
```

## Output:

The program will output the current board state after calling the necessary functions. For example,

```
# #
# #

# 1
# #

# 1
1 #

# 1
1 1

Here is the final board
* 1
1 1
End
```

Here is the final board example above: the bomb at `(0,0)` is revealed as `*` and numbered cells are shown as digits.

## Files in this exercise:

```
minesweeper.cpp    # implement your solution here
README.md          # This file (DO NOT MODIFY)
Makefile           # Build automation
tests/             # testcases (generated via helper scripts)
```

## Notes and hints:

- Make sure `update_values` computes correct 8-way neighbour counts for every non-bomb cell.
- Implement `reveal_on_click` carefully - the flood-fill for zeros must reveal all connected zero cells and their perimeter numbered cells.
- If the click reveals a bomb, reveal that cell and return `true` immediately (game over).
- If all non-bomb cells become revealed, return `true` to signal game completion; otherwise return `false`.
- You can directly index the array pointers passed in to the function. For example, `bomb[0][0]` is valid in `update_values`.
# Make Commands

```
make             # Build and Run Tests
make <problem>   # Build
make runtests    # Run Tests
make clean       # Clean Temporary Files
```
Please read Makefile to understand the above commands!

# VS Code interface

## Opening the Correct Folder in VS Code
You can open this folder in VS Code. The problem folder is configured to enable debugging. You must open the main problem folder, not a single file and not any subfolder inside it. The correct folder is the one that contains a folder named `.vscode`, another folder named `tests`, and your source code files. 

## Running the Program Using Debug Mode
- Click `Run and Debug` icon in the left sidebar > select the testcase from the `Launch` dropdown and click `Start Debugging` i.e. the green color play icon. 
- You can switch between different testcases i.e. (test 1), (test 2), etc. using this `Launch` dropdown.
- To run a testcase of your choice i.e. using your desired input, select `Launch ... (custom input)` from the `Launch` dropdown.
- After execution, the program output appears in the `Terminal` panel. Make sure you are viewing the `Terminal`, not the `Debug Console`.
- You may place breakpoints to pause the program at any desired location. To add a breakpoint, click on the left side of the code next to a line number. A red dot will appear. When you run the program, it will stop at that line so you can see how the program is executing step by step.

## Running all Testcases and view status
- Click on `Terminal` > `Run Task` > `Run all minesweeper tests`. All test cases are executed one by one automatically. For each test case, the report displays the test number, whether it passed or failed, the expected output, and the actual output produced by your program in the `Terminal`.

# Bodhitree - Upload your code (Only for exams)
- Ignore this for practice questions. You must upload your code only for the weekly lab evaluations or lab exams
- Login onto [robin.bodhi.cse.iitb.ac.in](robin.bodhi.cse.iitb.ac.in). Note that Internet is disabled. Type the URL manually
- Navigate to the CS101 course
    - Click `Labs`
    - Choose the desired lab
    - Click `Lab Activities` 
    - Click the program name for today
    - Paste your code in the box
    - Click `Submit`
- Once done, logout from Bodhitree
- That's all for today. See you in the next lab! :thumbsup:

# General Instructions

- Write your code only between the two markers i.e. the comment lines as shown below
    - `// Your code starts from here -- DO NOT EDIT ANYTHING ABOVE`
    - `// Your code ends here -- DO NOT EDIT ANYTHING BELOW`
- Do not delete or change these comment lines
- Do not write code above the first comment or below the second comment
- Read all `.h`, `.cpp` files, and complete problem statement carefully before starting.
- Do not include any additional header files.
- Understand the input and output format and follow it exactly. Do not print extra messages, prompts, or debugging output.
- Do not hardcode values based on sample test cases.
- Do not modify files other than the specified files. Any other changes will not be considered during evaluation.
- Use meaningful variables function names.
- You are expected to submit an efficient implementation. Inefficient solutions will lose marks.
- You may create helper functions and declare global variables within the file.
- We may call your function(s) with with different inputs to test its  correctness and efficiency in a single run. Therefore, ensure that any global state is properly reset between calls if necessary.
