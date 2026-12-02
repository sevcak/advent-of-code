#include <iostream>
#include <fstream>
#include <string>
#include <string_view>
#include <algorithm>
#include <vector>
#include <ranges>
#include <functional>
#include <print>

constexpr std::string_view waypoints = "roygbv";
constexpr int N = waypoints.size();

constexpr char first_waypoint = 'r';
constexpr int start_idx = waypoints.find(first_waypoint);

int waypoint_distance(int from, int to)
{
    return to > from ? to - from : to + (N - from);
}

int distance_travelled(const std::vector<int> &waypoint_indices)
{
    int total_distance = 0;

    int current_idx = 0;
    for (const int next_waypoint_idx : waypoint_indices) {
        total_distance += waypoint_distance(current_idx, next_waypoint_idx);

        current_idx = next_waypoint_idx;
    }

    return total_distance;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        std::cout << "Input file not specified." << std::endl;
        return EXIT_FAILURE;
    }

    std::ifstream infile{ argv[1] };
    std::string program;
    std::getline(infile, program);

    auto route = program
        | std::views::transform([](char c) { return static_cast<int>(waypoints.find(c)); })
        | std::ranges::to<std::vector>();

    std::ranges::sort(route, std::ranges::greater{},
        [](int idx) { return waypoint_distance(start_idx, idx); });

    std::println("{}", distance_travelled(route));

    return EXIT_SUCCESS;
}