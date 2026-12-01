#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <fstream>
#include <unordered_map>
#include <vector>

struct freq_pair
{
    int number;
    int count;
};

bool cmp_freq_pairs(const freq_pair &a, const freq_pair &b)
{
    if (a.count != b.count) {
        return a.count > b.count;
    }
    return a.number > b.number;
}

std::vector<freq_pair> sorted_freqs(std::unordered_map<int, int> freq_map)
{
    std::vector<freq_pair> freq_pairs;

    for (auto [num, count] : freq_map) {
        freq_pairs.emplace_back(freq_pair{ num, count });
    }
    std::sort(freq_pairs.begin(), freq_pairs.end(), cmp_freq_pairs);

    return freq_pairs;
}

int main(int argc, char *argv[])
{
    if (argc < 2) {
        std::cout << "Input file not specified." << std::endl;
        return EXIT_FAILURE;
    }

    std::ifstream infile(argv[1]);

    std::unordered_map<int, int> freq_map;
    int num;
    while (infile >> num) {
        freq_map[num]++;
    }

    std::vector<freq_pair> freq_pairs = sorted_freqs(freq_map);

    std::cout << freq_pairs[0].number * freq_pairs[1].number * freq_pairs[2].number << std::endl;
    return EXIT_SUCCESS;
}