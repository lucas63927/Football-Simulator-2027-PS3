#include "simulator.h"
#include <algorithm>

namespace football {
static unsigned int next_random(unsigned int& seed) {
    seed = seed * 1664525u + 1013904223u;
    return seed;
}

std::vector<Match> make_round_robin(int team_count) {
    std::vector<Match> matches;
    if (team_count < 2) return matches;

    std::vector<int> rotation;
    for (int i = 0; i < team_count; ++i) rotation.push_back(i);
    if (team_count % 2 != 0) rotation.push_back(-1);

    const int count = static_cast<int>(rotation.size());
    for (int round = 0; round < count - 1; ++round) {
        for (int i = 0; i < count / 2; ++i) {
            int a = rotation[i], b = rotation[count - 1 - i];
            if (a < 0 || b < 0) continue;

            Match match;
            match.home = (round % 2 == 0) ? a : b;
            match.away = (round % 2 == 0) ? b : a;
            matches.push_back(match);
        }

        int last = rotation.back();
        for (int i = count - 1; i > 1; --i) rotation[i] = rotation[i - 1];
        rotation[1] = last;
    }
    return matches;
}

void simulate_match(Match& match, unsigned int& seed) {
    if (match.played || match.home < 0 || match.away < 0) return;
    match.home_goals = static_cast<int>(next_random(seed) % 4u);
    match.away_goals = static_cast<int>(next_random(seed) % 4u);
    match.played = true;
}

void apply_result(std::vector<Team>& teams, const Match& match) {
    if (!match.played || match.home < 0 || match.away < 0 ||
        match.home >= static_cast<int>(teams.size()) ||
        match.away >= static_cast<int>(teams.size())) return;

    Team& home = teams[match.home];
    Team& away = teams[match.away];
    ++home.played;
    ++away.played;
    home.goals_for += match.home_goals;
    home.goals_against += match.away_goals;
    away.goals_for += match.away_goals;
    away.goals_against += match.home_goals;

    if (match.home_goals > match.away_goals) {
        ++home.wins; ++away.losses; home.points += 3;
    } else if (match.home_goals < match.away_goals) {
        ++away.wins; ++home.losses; away.points += 3;
    } else {
        ++home.draws; ++away.draws;
        ++home.points; ++away.points;
    }
}

std::vector<StandingRow> build_table(const std::vector<Team>& teams) {
    std::vector<StandingRow> rows;
    for (int i = 0; i < static_cast<int>(teams.size()); ++i) {
        rows.push_back({i, teams[i].points, teams[i].goal_difference(), teams[i].goals_for});
    }

    std::stable_sort(rows.begin(), rows.end(),
        [](const StandingRow& a, const StandingRow& b) {
            if (a.points != b.points) return a.points > b.points;
            if (a.goal_difference != b.goal_difference)
                return a.goal_difference > b.goal_difference;
            return a.goals_for > b.goals_for;
        });
    return rows;
}
}
