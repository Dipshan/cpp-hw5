// File: baseballElimination.h
// This file defines the class interfaces for the Baseball Elimination problem solution.
// It includes the MaxFlow class for flow network operations and BaseballElimination class for team analysis.

#ifndef BASEBALL_ELIMINATION_H
#define BASEBALL_ELIMINATION_H


#include <iostream> // for standard input/output stream operations (cin, cout, cerr)
#include <string> // defines the std::string class, which is used for handling text data
#include <fstream> // for file input/output operations including file reading and stream handling
#include <filesystem> // for file system operations including file existence checks and path manipulation
#include <queue> // defines std::queue class which is required data structure for this project
#include <vector> // defines std::vector class, used to track clerk availability and service times
#include <random> // defines std::mt19937 class, used for random number generation for customer arrivals and service times
#include <algorithm> // for STL algorithms like std::min, std::max, and std::fill used in flow calculations
#include <climits> // for integer limits constants like INT_MAX used in flow network capacity initialization
#include <unordered_map> // for hash table implementation used to store team name to index mappings
#include <cstdio>  // for snprintf used in precision formatting


// MaxFlow class implements the Edmonds-Karp algorithm
// For computing maximum flow using BFS to find augmenting paths in the flow network
// This is used to solve the baseball elimination problem
class MaxFlow {
private:
    int n; // Number of nodes in the flow network
    std::vector<std::vector<int> > capacity; // Capacity matrix for edges
    std::vector<std::vector<int> > flow; // Flow matrix tracking current flow
    std::vector<int> parent; // Parent array for BFS

    // Breadth-First Search to find an augmenting path from source to sink
    // @param s - Source node
    // @param t - Sink node
    // @return True if a path exists, false otherwise
    bool bfs(int s, int t);

public:
    // Constructor initializes the flow network with given number of nodes
    // @param numNodes - Number of nodes in the flow network
    MaxFlow(int numNodes);

    // Add a directed edge with given capacity to the flow network
    // @param u - From node
    // @param v - To node
    // @param cap - Capacity of the edge
    void addEdge(int u, int v, int cap);

    // Compute maximum flow from source to sink using Edmonds-Karp algorithm
    // @param s - Source node
    // @param t - Sink node
    // @return Maximum flow value
    int computeMaxFlow(int s, int t);

    // Get the minimum cut (nodes reachable from source in residual graph)
    // @param s - Source node
    // @return Boolean vector where true indicates node is on source side of min cut
    std::vector<bool> getMinCut(int s);
};

// BaseballElimination class handles the baseball elimination problem
// using max flow min cut approach to determine which teams are mathematically eliminated
class BaseballElimination {
private:
    int numTeams; // Number of teams in division
    std::vector<std::string> teams; // Team names
    std::vector<int> wins; // Current wins for each team
    std::vector<int> losses; // Current losses for each team
    std::vector<int> remaining; // Remaining games for each team
    std::vector<std::vector<int> > games; // Games matrix: games[i][j] = remaining games between team i and j
    std::unordered_map<std::string, int> teamIndex; // Map team names to indices

    // Check for trivial elimination case
    // Where another team already has more wins than the maximum possible wins for the given team
    // @param team - Index of team to check
    // @param reason - Output parameter storing elimination reason if eliminated
    // @return True if trivially eliminated, false otherwise
    bool isTriviallyEliminated(int team, std::string &reason);

    // Build the flow network for non-trivial elimination check
    // @param team - Team index we're checking for elimination
    // @param flowNetwork - Output parameter for the constructed flow network
    // @param gamePairs - Output vector of game pairs (i,j)
    // @param teamNodeMap - Output mapping from team indices to node indices
    // @param source - Output source node index
    // @param sink - Output sink node index
    void buildNetwork(int team, MaxFlow &flowNetwork,
                      std::vector<std::pair<int, int> > &gamePairs,
                      std::vector<int> &teamNodeMap,
                      int &source, int &sink);

    // Check for non-trivial elimination using max flow min cut
    // A team is eliminated if max flow < total remaining games among other teams
    // @param team - Team index to check
    // @param reason - Output parameter storing elimination reason
    // @return True if non-trivially eliminated, false otherwise
    bool isNonTriviallyEliminated(int team, std::string &reason);

public:
    // Constructor reads baseball data from file
    // @param filename - Name of the file containing baseball data
    BaseballElimination(const std::string &filename);

    // Analyze and display elimination status for all teams
    void analyzeElimination();
};

#endif
