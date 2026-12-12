# CS501 HW5 - BASEBALL ELIMINATION PROBLEM

### Author: Deepshan Adhikari
### Email: deepadh@siue.edu
### Student ID: 800846035

---

### Project Description
- This is a C++ program that solves the Baseball Elimination Problem using Max Flow Algorithms.
- The program determines which baseball teams are mathematically eliminated from winning their division based on current standings and remaining schedules.
- It uses the Edmonds-Karp algorithm for maximum flow computation and min-cut analysis to identify elimination scenarios.
- The program reads baseball data files and provides detailed elimination analysis for each team.

---

### Features
The program provides the following functionalities:
1. **Trivial Elimination Detection:** Identifies cases where a team cannot mathematically catch up to another team's win count
2. **Non-Trivial Elimination Detection:** Uses max flow/min cut to identify complex elimination scenarios involving multiple teams
3. **Comprehensive Analysis:** Provides detailed mathematical reasoning for each elimination case
4. **Input Validation:** Robust file format validation and error handling

---

### Algorithm & Data Structures
```
Core Max Flow components:

std::vector<std::vector<int>> capacity   // Flow network capacity matrix
std::vector<std::vector<int>> flow      // Current flow values
std::vector<int> parent                // BFS parent array for augmenting
std::queue<int>                       // BFS queue implementation
```

### Network Construction:
- Source node → Game nodes → Team nodes → Sink node
- Game nodes represent remaining games between teams
- Team nodes have capacities based on maximum possible wins
- Min-cut identifies the eliminating subset of teams

---

### Project Structure
```
HW5/
 |- baseballElimination/
      |- baseballElimination.cpp   // Implementation of max flow algorithm and elimination analysis
      |- baseballElimination.h     // Header file with class definitions
 |- input/
      |- BE1.txt
      |- BE2.txt
      |- BE3.txt
      |- BE4.txt
      |- BE5.txt
      |- BE6.txt
  |- main.cpp                      // Main program with user interface
  |- README.md
```

---

### How to Compile and Run
This program is designed to be compiled and run using **CLion IDE**. But can also be use in **VSCode**.
1. Open the project in CLion or VSCode.
2. Click on green play button on top of main.cpp file to run the code.
3. Click on red stop button to terminate the process.
4. File Path: Use ```../input/BE1.txt``` format for input.
5. Press enter to exit the program

---

### Input File Format
The program accepts baseball data files in the following format:

```
Example (BE1.txt):

5
NewYork       75 59 28 0 3 8 7 3
Baltimore     71 63 28 3 0 2 7 4
Boston        69 66 27 8 2 0 0 0
Toronto       63 72 27 7 7 0 0 0
TampaBay      49 86 27 3 4 0 0 0
```

---

### Output Format
The program outputs elimination analysis in the following format:

```
Baseball Elimination
--------------------------------------------------
Please enter name of input file (e.g., ../input/BE1.txt): 
../input/BE1.txt

File ../input/BE1.txt found.
Processing ../input/BE1.txt .....

NewYork is NOT eliminated.

Baltimore is NOT eliminated.

Boston is NOT eliminated.

Toronto is NOT eliminated.

TampaBay is eliminated
They can win at most 49 + 27 = 76 games.
NewYork, Baltimore, Boston and Toronto have won a total of 278 games.
They play each other 27 times.
So on average, each wins 305/4 = 76.25 games.


Process finished with exit code 0
```

---

### Mathematical Foundation

1. Trivial Elimination:  
- Occurs when wins[team] + remaining[team] < wins[opponent] for any opponent

2. Non-Trivial Elimination:
- Construct flow network where max flow represents distributable wins

3. If ```max_flow < total_remaining_games```, team is eliminated


4. Min-cut identifies the subset of teams causing elimination


5. Uses the inequality: ```total_wins(R) + games_within(R) > |R| × max_possible_wins```