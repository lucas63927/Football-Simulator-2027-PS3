#pragma once
#include <string>
#include <vector>

namespace football {
struct Team {
    std::string name;
    int points = 0, played = 0, wins = 0, draws = 0, losses = 0;
    int goals_for = 0, goals_against = 0;
    int goal_difference() const { return goals_for - goals_against; }
};
struct Match {
    int home = -1, away = -1;
    int home_goals = 0, away_goals = 0;
    bool played = false;
};
struct StandingRow {
    int team_index = -1;
    int points = 0, goal_difference = 0, goals_for = 0;
};
std::vector<Match> make_round_robin(int team_count);
void simulate_match(Match& match, unsigned int& seed);
void apply_result(std::vector<Team>& teams, const Match& match);
std::vector<StandingRow> build_table(const std::vector<Team>& teams);
}
