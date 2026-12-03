#include <fstream>
#include <print>
#include <cstdlib>
#include <vector>
#include <cassert>

using cell = char;
constexpr cell CELL_TREE = '#';
// constexpr cell CELL_EMPTY = '.';

struct grid {
    std::size_t width = 0;
    std::size_t height = 0;
    std::vector<cell> cells;

    constexpr cell get(std::size_t x, std::size_t y) const
    {
        assert(x < width);
        assert(y < height);
        return cells[y * width + x];
    }
};

grid parse_input(std::ifstream &infile)
{
    grid g;

    for (std::string line; std::getline(infile, line);)
    {
        g.width = line.size();

        for (auto c : line) {
            g.cells.push_back(c);
        }
    }
    g.height = g.cells.size() / g.width;

    return g;
}

std::size_t find_squares(const grid &g, std::size_t left_x, std::size_t top_y)
{
    // Check upper left corner.
    if (g.get(left_x, top_y) != CELL_TREE) {
        return 0;
    }

    std::size_t squares_found = 0;

    std::size_t square_side = 1;
    const std::size_t max_width = g.width - left_x - 1;
    for (std::size_t bot_y = top_y + 1; bot_y < g.height && square_side <= max_width; bot_y++)
    {
        // Check lower left corner.
        if (g.get(left_x, bot_y) == CELL_TREE) {
            // Check upper right and lower right corners.
            const std::size_t right_x = left_x + square_side;
            if (g.get(right_x, top_y) == CELL_TREE && g.get(right_x, bot_y) == CELL_TREE) {
                squares_found++;
            }
        }

        square_side++;
    }

    return squares_found;
}

std::size_t solve(const grid &forest)
{
    std::size_t total_squares = 0;

    for (std::size_t y = 0; y < forest.height; y++) {
        for (std::size_t x = 0; x < forest.width; x++) {
            total_squares += find_squares(forest, x, y);
        }
    }

    return total_squares;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        std::println(stderr, "Input file not specified.");
        return EXIT_FAILURE;
    }
    std::ifstream infile{ argv[1] };
    if (!infile) {
        std::println(stderr, "Cannot open {}.", argv[1]);
        return EXIT_FAILURE;
    }

    const grid forest = parse_input(infile);

    auto answer = solve(forest);

    std::println("{}", answer);
}