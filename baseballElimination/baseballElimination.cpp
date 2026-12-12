// File: baseballElimination.cpp
// Implementation of the Baseball Elimination solver using Max Flow algorithms
// Determines mathematical elimination of teams using flow networks and min-cut analysis

#include "baseballElimination.h"

// Initialize flow network with given number of nodes
MaxFlow::MaxFlow(int numNodes) : n(numNodes), capacity(numNodes, std::vector<int>(numNodes, 0)),
                                 flow(numNodes, std::vector<int>(numNodes, 0)), parent(numNodes) {
}

// Find augmenting path from source to sink using BFS
bool MaxFlow::bfs(int s, int t) {
    std::fill(parent.begin(), parent.end(), -1);
    parent[s] = -2;
    std::queue<int> q;
    q.push(s);

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v = 0; v < n; v++) {
            // If node is unvisited and has residual capacity
            if (parent[v] == -1 && capacity[u][v] - flow[u][v] > 0) {
                parent[v] = u;
                if (v == t) return true; // Path found to sink
                q.push(v);
            }
        }
    }
    return false; // No path to sink
}

// Add directed edge with specified capacity
void MaxFlow::addEdge(int u, int v, int cap) {
    capacity[u][v] += cap;
}

// Compute maximum flow from source to sink using Edmonds-Karp algorithm
int MaxFlow::computeMaxFlow(int s, int t) {
    // Reset all flows to zero
    for (auto &row: flow) std::fill(row.begin(), row.end(), 0);
    int maxFlow = 0;

    // Find augmenting paths until none exist
    while (bfs(s, t)) {
        // Find bottleneck capacity along the path
        int pathFlow = INT_MAX;
        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            pathFlow = std::min(pathFlow, capacity[u][v] - flow[u][v]);
        }

        // Update flow along the augmenting path
        for (int v = t; v != s; v = parent[v]) {
            int u = parent[v];
            flow[u][v] += pathFlow; // Increase forward flow
            flow[v][u] -= pathFlow; // Decrease reverse flow
        }
        maxFlow += pathFlow;
    }
    return maxFlow;
}

// Get minimum cut - nodes reachable from source in residual graph
std::vector<bool> MaxFlow::getMinCut(int s) {
    std::vector<bool> visited(n, false);
    std::queue<int> q;
    q.push(s);
    visited[s] = true;

    while (!q.empty()) {
        int u = q.front();
        q.pop();
        for (int v = 0; v < n; v++) {
            // If edge has residual capacity and node is unvisited
            if (!visited[v] && capacity[u][v] - flow[u][v] > 0) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
    return visited;
}

// Read and parse baseball data from input file
BaseballElimination::BaseballElimination(const std::string &filename) {
    std::ifstream file(filename);
    if (!file.is_open()) throw std::runtime_error("Cannot open file: " + filename);

    file >> numTeams;
    teams.resize(numTeams);
    wins.resize(numTeams);
    losses.resize(numTeams);
    remaining.resize(numTeams);
    games.resize(numTeams, std::vector<int>(numTeams, 0));

    // Read data for each team
    for (int i = 0; i < numTeams; i++) {
        std::string teamName;
        file >> teamName;

        // Handle multi-word team names by reading until we find numerical data
        std::string token;
        while (file >> token) {
            bool isNumber = std::all_of(token.begin(), token.end(), ::isdigit);
            if (isNumber) {
                wins[i] = std::stoi(token);
                break;
            }
            teamName += " " + token;
        }

        teams[i] = teamName;
        teamIndex[teamName] = i;
        file >> losses[i] >> remaining[i];

        // Read games matrix - remaining games against each opponent
        for (int j = 0; j < numTeams; j++) {
            file >> games[i][j];
        }
    }
    file.close();
}

// Check if team is trivially eliminated (another team has more wins than our maximum possible)
bool BaseballElimination::isTriviallyEliminated(int team, std::string &reason) {
    int maxPossibleWins = wins[team] + remaining[team];

    for (int i = 0; i < numTeams; i++) {
        if (i != team && wins[i] > maxPossibleWins) {
            reason = "They can win at most " + std::to_string(wins[team]) + " + " +
                     std::to_string(remaining[team]) + " = " + std::to_string(maxPossibleWins) +
                     " games.\n" + teams[i] + " has already won " + std::to_string(wins[i]) + " games.";
            return true;
        }
    }
    return false;
}

// Build flow network for non-trivial elimination check
// Network structure: Source -> Game Nodes -> Team Nodes -> Sink
void BaseballElimination::buildNetwork(int team, MaxFlow &flowNetwork,
                                       std::vector<std::pair<int, int> > &gamePairs,
                                       std::vector<int> &teamNodeMap, int &source, int &sink) {
    // Count game nodes needed for remaining games between other teams
    int gameNodeCount = 0;
    for (int i = 0; i < numTeams; i++) {
        if (i == team) continue;
        for (int j = i + 1; j < numTeams; j++) {
            if (j != team && games[i][j] > 0) gameNodeCount++;
        }
    }

    // Total nodes: source + game nodes + team nodes + sink
    int totalNodes = 1 + gameNodeCount + (numTeams - 1) + 1;
    flowNetwork = MaxFlow(totalNodes);
    source = 0;
    sink = totalNodes - 1;

    gamePairs.clear();
    teamNodeMap.assign(numTeams, -1);

    // Create nodes for each game pair and connect to source
    int currentNode = 1;
    for (int i = 0; i < numTeams; i++) {
        if (i == team) continue;
        for (int j = i + 1; j < numTeams; j++) {
            if (j != team && games[i][j] > 0) {
                gamePairs.push_back({i, j});
                // Source supplies total games to be distributed
                flowNetwork.addEdge(source, currentNode, games[i][j]);
                currentNode++;
            }
        }
    }

    // Create nodes for each team (except the one being checked)
    for (int i = 0; i < numTeams; i++) {
        if (i != team) teamNodeMap[i] = currentNode++;
    }

    // Connect game nodes to corresponding team nodes with infinite capacity
    // This allows wins to be assigned to either team in the pair
    currentNode = 1;
    for (auto &gamePair: gamePairs) {
        flowNetwork.addEdge(currentNode, teamNodeMap[gamePair.first], INT_MAX);
        flowNetwork.addEdge(currentNode, teamNodeMap[gamePair.second], INT_MAX);
        currentNode++;
    }

    // Connect team nodes to sink with capacity limiting their maximum wins
    int maxPossibleWins = wins[team] + remaining[team];
    for (int i = 0; i < numTeams; i++) {
        if (i != team) {
            // Capacity = how many more wins this team can have without eliminating our team
            int capacity = std::max(0, maxPossibleWins - wins[i]);
            flowNetwork.addEdge(teamNodeMap[i], sink, capacity);
        }
    }
}

// Check if team is non-trivially eliminated using max flow analysis
bool BaseballElimination::isNonTriviallyEliminated(int team, std::string &reason) {
    std::vector<std::pair<int, int> > gamePairs;
    std::vector<int> teamNodeMap;
    int source, sink;
    MaxFlow flowNetwork(1);

    buildNetwork(team, flowNetwork, gamePairs, teamNodeMap, source, sink);

    // Calculate total remaining games between all other teams
    int totalRemainingGames = 0;
    for (int i = 0; i < numTeams; i++) {
        if (i == team) continue;
        for (int j = i + 1; j < numTeams; j++) {
            if (j != team) totalRemainingGames += games[i][j];
        }
    }

    // Compute maximum flow - represents how many wins can be distributed without elimination
    int maxFlow = flowNetwork.computeMaxFlow(source, sink);

    // If max flow < total games, team is eliminated (not all games can be distributed)
    if (maxFlow < totalRemainingGames) {
        auto minCut = flowNetwork.getMinCut(source);
        std::vector<int> eliminatingTeams;

        // Find teams on the source side of min cut (the eliminating subset)
        for (int i = 0; i < numTeams; i++) {
            if (i != team && teamNodeMap[i] != -1 && minCut[teamNodeMap[i]]) {
                eliminatingTeams.push_back(i);
            }
        }

        int maxPossibleWins = wins[team] + remaining[team];
        reason = "They can win at most " + std::to_string(wins[team]) + " + " +
                 std::to_string(remaining[team]) + " = " + std::to_string(maxPossibleWins) + " games.";

        if (!eliminatingTeams.empty()) {
            // Calculate total wins and games within the eliminating subset
            int totalWins = 0;
            int gamesWithinSubset = 0;

            for (int teamIdx: eliminatingTeams) {
                totalWins += wins[teamIdx];
            }

            // Count games between teams in the eliminating subset
            for (size_t i = 0; i < eliminatingTeams.size(); i++) {
                for (size_t j = i + 1; j < eliminatingTeams.size(); j++) {
                    gamesWithinSubset += games[eliminatingTeams[i]][eliminatingTeams[j]];
                }
            }

            // Build elimination reason showing the mathematical proof
            reason += "\n";
            for (size_t i = 0; i < eliminatingTeams.size(); i++) {
                reason += teams[eliminatingTeams[i]];
                if (i < eliminatingTeams.size() - 1) {
                    reason += (i == eliminatingTeams.size() - 2) ? " and " : ", ";
                }
            }

            // Calculate and format average wins with 2-digit precision
            double averageWins = (totalWins + gamesWithinSubset) / (double) eliminatingTeams.size();
            char formattedAverage[20];
            snprintf(formattedAverage, sizeof(formattedAverage), "%.2f", averageWins);

            reason += " have won a total of " + std::to_string(totalWins) + " games.\n" +
                    "They play each other " + std::to_string(gamesWithinSubset) + " times.\n" +
                    "So on average, each wins " + std::to_string(totalWins + gamesWithinSubset) + "/" +
                    std::to_string(eliminatingTeams.size()) + " = " + formattedAverage + " games.";
        }
        return true;
    }
    return false;
}

// Analyze and display elimination status for all teams
void BaseballElimination::analyzeElimination() {
    for (int i = 0; i < numTeams; i++) {
        std::string reason;
        bool eliminated = isTriviallyEliminated(i, reason) || isNonTriviallyEliminated(i, reason);

        std::cout << teams[i] << (eliminated ? " is eliminated" : " is NOT eliminated.") << std::endl;
        if (eliminated) std::cout << reason << std::endl;
        std::cout << std::endl;
    }
}
