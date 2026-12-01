#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <unordered_map>
#include <vector>

struct freq_pair
{
    int number;
    int count;
};

bool cmp_freq_pairs_count_descending(const freq_pair &a, const freq_pair &b)
{
    if (a.count != b.count) {
        return a.count > b.count;
    }
    return a.number < b.number;
}

bool cmp_freq_pairs_count_ascending(const freq_pair &a, const freq_pair &b)
{
    if (a.count != b.count) {
        return a.count < b.count;
    }
    return a.number < b.number;
}

std::vector<freq_pair> sorted_freqs(std::unordered_map<int, int> freq_map)
{
    std::vector<freq_pair> freq_pairs;

    for (auto [num, count] : freq_map) {
        freq_pairs.emplace_back(freq_pair{ num, count });
    }
    std::sort(freq_pairs.begin(), freq_pairs.end(), cmp_freq_pairs_count_ascending);

    return freq_pairs;
}

std::unordered_map<int, int> parse_input(std::filesystem::path path)
{
    std::ifstream infile(path);

    std::unordered_map<int, int> freq_map;
    int num;
    while (infile >> num) {
        freq_map[num]++;
    }

    return freq_map;
}

int solve(std::unordered_map<int, int> freqs)
{

    std::vector<freq_pair> freq_pairs = sorted_freqs(freqs);

    return freq_pairs[0].number * freq_pairs[1].number * freq_pairs[2].number;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        std::cout << "Input file not specified." << std::endl;
        return EXIT_FAILURE;
    }

    std::unordered_map<int, int> freqs = parse_input(std::filesystem::path(argv[1]));

    int result = solve(freqs);

    std::cout << result << std::endl;

    return EXIT_SUCCESS;
}