#include <iostream>
#include <fstream>
#include <string_view>

constexpr std::string_view waypoints = "roygbv";

int main(int argc, char *argv[])
{
    if (argc < 2) {
        std::cout << "Input file not specified." << std::endl;
        return EXIT_FAILURE;
    }
    std::ifstream infile(argv[1]);

    int total_distance = 0;

    int current_idx = 0;
    for (char c; infile >> c;) {
        const int next_waypoint_idx = waypoints.find(c);

        int distance = next_waypoint_idx > current_idx
            ? next_waypoint_idx - current_idx
            : next_waypoint_idx + (waypoints.size() - current_idx);

        // std::cout << "Travelling to " << c << " with a distance of " << distance << ".\n";

        total_distance += distance;

        current_idx = next_waypoint_idx;
    }

    std::cout << total_distance << std::endl;

    return EXIT_SUCCESS;
}