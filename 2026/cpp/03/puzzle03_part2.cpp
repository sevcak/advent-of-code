#include <fstream>
#include <print>
#include <cstdlib>
#include <vector>
#include <cassert>

using cell = char;
constexpr cell CELL_TREE = '#';

struct grid {
    int width = 0;
    int height = 0;
    std::vector<cell> cells;

    constexpr cell get(int x, int y) const
    {
        assert(x >= 0);
        assert(x < width);
        assert(y >= 0);
        assert(y < height);
        return cells[y * width + x];
    }

    constexpr void set(int x, int y, cell value)
    {
        assert(x >= 0);
        assert(x < width);
        assert(y >= 0);
        assert(y < height);
        cells[y * width + x] = value;
    }

    constexpr bool is_inside(int x, int y) const
    {
       return x >= 0 && x < width && y >= 0 && y < height; 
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

int solve(grid &forest)
{
    int total_squares = 0;

    for (int y0 = 0; y0 < forest.height; y0++) {
        for (int x0 = 0; x0 < forest.width; x0++) {
            if (forest.get(x0, y0) != CELL_TREE) {
                continue;
            }

            for (int y1 = y0; y1 < forest.height; y1++) {
                for (int x1 = x0; x1 < forest.width; x1++) {
                    if (x0 == x1 && y0 == y1) {
                        continue;
                    }
                    if (forest.get(x1, y1) != CELL_TREE) {
                        continue;
                    }
                    if (x1 == x0) {
                        // Also checked when y0 == y1 (no rotation), do not check twice.
                        continue;
                    }

                    int dx = x1 - x0;
                    int dy = y1 - y0;

                    int x2 = x0 - dy;
                    int y2 = y0 + dx;
                    if (!forest.is_inside(x2, y2) || forest.get(x2, y2) != CELL_TREE) {
                        continue;
                    }

                    int x3 = x2 + dx;
                    int y3 = y2 + dy;
                    if (forest.is_inside(x3, y3) && forest.get(x3, y3) == CELL_TREE) {
                        // std::println("Found a square with corners [{}, {}], [{}, {}], [{}, {}], [{}, {}]",
                        //     x0, y0, x1, y1, x2, y2, x3, y3);
                        total_squares++;
                    }

                }
            }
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

    grid forest = parse_input(infile);

    auto answer = solve(forest);

    std::println("{}", answer);
}